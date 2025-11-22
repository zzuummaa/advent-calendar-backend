#include "utils.hpp"
#include "time_utils.hpp"

#include "transport/routes.hpp"
#include "store/images.hpp"

#include <nlohmann/json.hpp>

#include <string>
#include <chrono>
#include <expected>

#include "config.hpp"
#include "models.hpp"

using namespace httplib;
using json = nlohmann::json;
namespace fs = std::filesystem;

// ---- Configurable constants ----
static const int MIN_IMAGE_ID = 1;
static const int MAX_IMAGE_ID = 31;

std::expected<std::string, ErrorResponse> get_device_id(const Request& req)
{
    auto it = req.headers.find("X-Device-Id");
    if (it == req.headers.end() || it->second.empty()) {
        return std::unexpected<ErrorResponse>({ .status = 400, .error = "missing X-Device-Id header" });
    }
    return it->second;
}

void json_error(Response& res, const ErrorResponse& content)
{
    res.set_content(to_json(content).dump(), "application/json");
}

int days_from_start_ago()
{
    DateTime date_time = moscow_date_time();
    return iso_date_time_diff_days(date_time, config_global().start_date);
}

CollectionResponse makeCollectionResponse(const std::vector<Claim>& claim)
{
    CollectionResponse response;

    response.status = 200;
    for (const auto& item: claim) {
        response.images.push_back({ .status = 0, .image_id = item.image_id, .image_url = get_image_url(item.image_id) });
    }

    return response;
}

// ---- Setup routes ----
void setup_routes(Server &svr, FileStore& store, const std::string &data_dir) {
    // GET /daily/current
    svr.Get("/daily/current", [&store](const Request& req, Response& res) {
        std::string device = get_device_id(req).value();

        auto days_from_start = days_from_start_ago();

        // TODO check image available

        int image_id = days_from_start;

        bool claimed = store.exists_claim(device, image_id);
        json resp = {
            { "status", 200 },
            {"date", now_iso_moscow()},
            {"image_id", image_id},
            {"filename", std::to_string(image_id) + ".png"},
            {"claimed", claimed}
        };
        res.set_content(resp.dump(), "application/json");
    });

    // GET /daily/claim
    svr.Get("/daily/claim", [&store](const Request& req, Response& res) {
        std::string device = get_device_id(req).value();

        auto days_from_start = days_from_start_ago();

        // TODO check image available

        int image_id = days_from_start;

        if (store.exists_claim(device, image_id)) {
            json_error(res, { .status = 409, .error = "Already claimed" });
            return;
        }

        // add claim and ensure user exists

        const std::string now = now_iso_moscow();

        Claim claim{ .user_id = device, .image_id = image_id, .claimed_at = now };
        store.add_claim(claim);

        User user{ .user_id = device, .created_at = now };
        store.upsert_user(user);

        ImageResponse response = { .status = 200, .image_id = image_id, .image_url = get_image_url(image_id) };
        res.set_content(to_json(response).dump(), "application/json");
    });

    // GET /collection
    svr.Get("/collection", [&store](const Request& req, Response& res) {
        std::string device = get_device_id(req).value();
        std::vector<Claim> items = store.find_claims_by_user(device);
        CollectionResponse response = makeCollectionResponse(items);
        res.set_content(to_json(response).dump(), "application/json");
    });

    // TODO refactor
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
    svr.Get("/leaderboard", [&store](const Request& req, Response& res) {
        auto score = store.counts_per_user();
        LeaderboardResponse response = { .status = 200, .score = score };
        res.set_content(to_json(response), "application/json");
    });

    // healthcheck
    svr.Get("/status", [](const Request&, Response& res){
        json ok = { {"status","ok"} };
        res.set_content(ok.dump(), "application/json");
    });

    svr.set_error_logger([](const Error& err, const Request* req) {
      std::cerr << to_string(err) << " while processing request";
      if (req) {
        std::cerr << ", client: " << req->get_header_value("X-Forwarded-For")
                  << ", request: '" << req->method << " " << req->path << " " << req->version << "'"
                  << ", host: " << req->get_header_value("Host");
      }
      std::cerr << std::endl;
    });

    svr.set_exception_handler([](const auto &req, auto &res, std::exception_ptr ep) {
        std::string error;
        try {
            std::rethrow_exception(ep);
        } catch (std::exception &e) {
            error = e.what();
        } catch (...) {
            // See the following NOTE
            error = "unknown error";
        }
        json_error(res, { .status = 500, .error = error });
    });
}
