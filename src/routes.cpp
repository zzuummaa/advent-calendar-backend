#include "routes.hpp"
#include "images.hpp"

#include <nlohmann/json.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>
#include <map>
#include <algorithm>
#include <chrono>

using namespace httplib;
using json = nlohmann::json;
namespace fs = std::filesystem;

// time utilities declared in time_utils.cpp
extern int moscow_day();
extern int moscow_month();
extern std::string now_iso_moscow();

// ---- Configurable constants ----
static const int MIN_IMAGE_ID = 1;
static const int MAX_IMAGE_ID = 31;

// ---- Thread-safety for file ops ----
static std::mutex file_mutex;

// ---- Helpers: atomic read/write JSON files ----
static json load_json_file(const std::string &path) {
    std::lock_guard<std::mutex> lock(file_mutex);
    if (!fs::exists(path)) return json::array();
    std::ifstream ifs(path);
    if (!ifs) return json::array();
    try {
        json j;
        ifs >> j;
        return j;
    } catch (...) {
        std::cerr << "[WARN] Failed to parse JSON: " << path << std::endl;
        return json::array();
    }
}

static void atomic_write_file(const std::string &path, const std::string &content) {
    std::lock_guard<std::mutex> lock(file_mutex);
    std::string tmp = path + ".tmp";
    {
        std::ofstream ofs(tmp, std::ios::binary);
        ofs << content;
        ofs.flush();
        ofs.close();
    }
    fs::rename(tmp, path);
}

static void save_json_file(const std::string &path, const json &j) {
    atomic_write_file(path, j.dump(2));
}

// ---- Storage helpers (users and collections paths are derived from data_dir) ----
static std::string users_path(const std::string &data_dir) {
    return data_dir + "/users.json";
}
static std::string collections_path(const std::string &data_dir) {
    return data_dir + "/collections.json";
}

// Ensure user exists (upsert). user_id == device_id for simplicity
static void ensure_user_exists(const std::string &data_dir, const std::string &device_id) {
    json users = load_json_file(users_path(data_dir));
    bool found = false;
    for (auto &u : users) {
        if (u.value("device_id", "") == device_id) { found = true; break; }
    }
    if (!found) {
        json nu = {
            {"user_id", device_id},
            {"device_id", device_id},
            {"display_name", device_id},
            {"created_at", now_iso_moscow()}
        };
        users.push_back(nu);
        save_json_file(users_path(data_dir), users);
    }
}

// Check if claim exists for user+image
static bool claim_exists(const std::string &data_dir, const std::string &device_id, int image_id) {
    json coll = load_json_file(collections_path(data_dir));
    for (auto &c : coll) {
        if (c.value("user_id","") == device_id && c.value("image_id",-1) == image_id) return true;
    }
    return false;
}

// Add claim (assumes not exists)
static void add_claim(const std::string &data_dir, const std::string &device_id, int image_id) {
    json coll = load_json_file(collections_path(data_dir));
    json entry = {
        {"user_id", device_id},
        {"image_id", image_id},
        {"claimed_at", now_iso_moscow()}
    };
    coll.push_back(entry);
    save_json_file(collections_path(data_dir), coll);
}

// Read collection items for user
static json get_collection_for_user(const std::string &data_dir, const std::string &device_id) {
    json coll = load_json_file(collections_path(data_dir));
    json items = json::array();
    for (auto &c : coll) {
        if (c.value("user_id","") == device_id) items.push_back(c);
    }
    return items;
}

// Leaderboard: map user_id -> count, sorted desc
static json compute_leaderboard(const std::string &data_dir) {
    json coll = load_json_file(collections_path(data_dir));
    std::map<std::string,int> counts;
    for (auto &c : coll) {
        std::string uid = c.value("user_id", "");
        if (uid.empty()) continue;
        counts[uid] += 1;
    }
    // convert to json array
    std::vector<std::pair<std::string,int>> vect(counts.begin(), counts.end());
    std::sort(vect.begin(), vect.end(), [](auto &a, auto &b){ return a.second > b.second; });
    json out = json::array();
    for (auto &p : vect) {
        out.push_back({ {"user_id", p.first}, {"count", p.second} });
    }
    return out;
}

// ---- Setup routes ----
void setup_routes(Server &svr, Store& store, const std::string &data_dir) {
    // GET /daily/current
    svr.Get("/daily/current", [data_dir, &store](const Request& req, Response& res) {
        auto it = req.headers.find("X-Device-Id");
        if (it == req.headers.end() || it->second.empty()) {
            res.status = 400;
            json err = { {"error", "missing X-Device-Id header"} };
            res.set_content(err.dump(), "application/json");
            return;
        }
        std::string device = it->second;

        int month = moscow_month();
        int day = moscow_day();

        if (month != 12) {
            json resp = { {"status","no-image-today"}, {"message","Today is not in December"} };
            res.set_content(resp.dump(), "application/json");
            return;
        }
        int image_id = day;

        bool claimed = store.exists_claim(device, image_id);
        json resp = {
            {"date", now_iso_moscow()},
            {"image_id", image_id},
            {"filename", std::to_string(image_id) + ".png"},
            {"claimed", claimed}
        };
        res.set_content(resp.dump(), "application/json");
    });

    // POST /daily/claim
    svr.Post("/daily/claim", [data_dir](const Request& req, Response& res) {
        auto it = req.headers.find("X-Device-Id");
        if (it == req.headers.end() || it->second.empty()) {
            res.status = 400;
            json err = { {"error", "missing X-Device-Id header"} };
            res.set_content(err.dump(), "application/json");
            return;
        }
        std::string device = it->second;

        int month = moscow_month();
        int day = moscow_day();

        if (month != 12) {
            res.status = 400;
            json resp = { {"status","no-image-today"}, {"message","Outside December period"} };
            res.set_content(resp.dump(), "application/json");
            return;
        }
        int image_id = day;

        if (claim_exists(data_dir, device, image_id)) {
            res.status = 409;
            json resp = { {"status","already_claimed"} };
            res.set_content(resp.dump(), "application/json");
            return;
        }

        // add claim and ensure user exists
        add_claim(data_dir, device, image_id);
        ensure_user_exists(data_dir, device);

        json resp = { {"status","ok"}, {"image_id", image_id} };
        res.set_content(resp.dump(), "application/json");
    });

    // GET /collection
    svr.Get("/collection", [data_dir](const Request& req, Response& res) {
        auto it = req.headers.find("X-Device-Id");
        if (it == req.headers.end() || it->second.empty()) {
            res.status = 400;
            json err = { {"error", "missing X-Device-Id header"} };
            res.set_content(err.dump(), "application/json");
            return;
        }
        std::string device = it->second;
        json items = get_collection_for_user(data_dir, device);
        json resp = { {"items", items}, {"count", items.size()} };
        res.set_content(resp.dump(), "application/json");
    });

    // GET /images?id=N
    svr.Get("/images", [data_dir](const Request& req, Response& res) {
        if (!req.has_param("id")) {
            res.status = 400;
            json err = { {"error","missing id parameter"}, {"usage","/images?id=5"} };
            res.set_content(err.dump(), "application/json");
            return;
        }
        std::string idstr = req.get_param_value("id");
        int id = 0;
        try { id = std::stoi(idstr); } catch (...) { id = 0; }
        if (id < MIN_IMAGE_ID || id > MAX_IMAGE_ID) {
            res.status = 400;
            json err = { {"error","id out of range (1..31)"} };
            res.set_content(err.dump(), "application/json");
            return;
        }
        if (!image_file_exists(data_dir, id)) {
            res.status = 404;
            json err = { {"error","file not found"}, {"id", id} };
            res.set_content(err.dump(), "application/json");
            return;
        }
        std::string data = read_image_binary(data_dir, id);
        // Set caching headers optional
        res.set_content(data, "image/png");
        res.set_header("Cache-Control", "max-age=3600");
    });

    // GET /leaderboard
    svr.Get("/leaderboard", [data_dir](const Request& req, Response& res) {
        json items = compute_leaderboard(data_dir);
        json resp = { {"items", items} };
        res.set_content(resp.dump(), "application/json");
    });

    // healthcheck
    svr.Get("/status", [](const Request&, Response& res){
        json ok = { {"status","ok"} };
        res.set_content(ok.dump(), "application/json");
    });
}
