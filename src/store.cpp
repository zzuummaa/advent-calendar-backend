#include "store.hpp"

#include <nlohmann/json.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

namespace fs = std::filesystem;
using json = nlohmann::json;

// Internal helpers (anonymous namespace)
namespace {
	// Atomic write: write to tmp then rename
	inline void atomic_write(const std::string &path, const std::string &content)
	{
		std::string tmp = path + ".tmp"; {
			std::ofstream ofs(tmp, std::ios::binary);
			if (!ofs) throw std::runtime_error("open tmp for write failed: " + tmp);
			ofs << content;
			ofs.flush();
			if (!ofs) throw std::runtime_error("write failed: " + tmp);
			ofs.close();
		}
		std::error_code ec;
		fs::rename(tmp, path, ec);
		if (ec) {
			// try remove tmp and propagate
			fs::remove(tmp);
			throw std::runtime_error("rename tmp->path failed: " + ec.message());
		}
	}

	inline json load_json_or_empty(const std::string &path)
	{
		if (!fs::exists(path)) return json::array();
		std::ifstream ifs(path);
		if (!ifs) return json::array();
		try {
			json j;
			ifs >> j;
			return j;
		} catch (...) {
			// malformed -> return empty array to avoid crash
			std::cerr << "[store] warning: failed parsing JSON: " << path << "\n";
			return json::array();
		}
	}

	// Ensure file exists (create directory + empty array if missing)
	inline void ensure_json_file_exists(const std::string &path)
	{
		fs::create_directories(fs::path(path).parent_path());
		if (!fs::exists(path)) {
			std::ofstream ofs(path);
			ofs << "[]";
		}
	}
} // namespace

// --- Store implementation ---

Store::Store(const std::string &data_dir)
{
	fs::create_directories(data_dir);
	users_path_ = (fs::path(data_dir) / "users.json").string();
	collections_path_ = (fs::path(data_dir) / "collections.json").string();
	ensure_json_file_exists(users_path_);
	ensure_json_file_exists(collections_path_);
}

std::vector<User> Store::list_users()
{
	std::lock_guard<std::mutex> lk(mutex_);
	json j = load_json_or_empty(users_path_);
	std::vector<User> out;
	for (auto &item: j) {
		try { out.push_back(item.get<User>()); } catch (...) {
		}
	}
	return out;
}

std::optional<User> Store::find_user_by_device(const std::string &device_id)
{
	std::lock_guard<std::mutex> lk(mutex_);
	json j = load_json_or_empty(users_path_);
	for (auto &item: j) {
		if (item.value("device_id", std::string()) == device_id) {
			try {
				return item.get<User>();
			} catch (...) { return std::nullopt; }
		}
	}
	return std::nullopt;
}

void Store::upsert_user(const User &user)
{
	std::lock_guard<std::mutex> lk(mutex_);
	json jusers = load_json_or_empty(users_path_);
	bool found = false;
	for (auto &juser: jusers) {
		if (juser.value("device_id", std::string()) == user.device_id) {
			// update fields (but keep created_at if present)
			juser["display_name"] = user.display_name;
			// preserve existing created_at if present
			if (!juser.value("created_at", std::string()).empty()) {
				// do nothing
			} else {
				juser["created_at"] = user.created_at;
			}
			found = true;
			break;
		}
	}
	if (!found) {
		jusers.push_back(user);
	}
	atomic_write(users_path_, jusers.dump(2));
}

std::vector<Claim> Store::list_claims()
{
	std::lock_guard<std::mutex> lk(mutex_);
	json j = load_json_or_empty(collections_path_);
	std::vector<Claim> out;
	for (auto &item: j) {
		try { out.push_back(item.get<Claim>()); } catch (...) {
		}
	}
	return out;
}

std::vector<Claim> Store::find_claims_by_user(const std::string &user_id)
{
	std::lock_guard<std::mutex> lk(mutex_);
	json j = load_json_or_empty(collections_path_);
	std::vector<Claim> out;
	for (auto &item: j) {
		if (item.value("user_id", std::string()) == user_id) {
			try { out.push_back(item.get<Claim>()); } catch (...) {
			}
		}
	}
	return out;
}

bool Store::exists_claim(const std::string &user_id, int image_id)
{
	std::lock_guard<std::mutex> lk(mutex_);
	json j = load_json_or_empty(collections_path_);
	for (auto &item: j) {
		if (item.value("user_id", std::string()) == user_id && item.value("image_id", -1) == image_id) {
			return true;
		}
	}
	return false;
}

void Store::add_claim(const Claim &c)
{
	std::lock_guard<std::mutex> lk(mutex_);
	json j = load_json_or_empty(collections_path_);
	// avoid duplicate (defensive)
	for (auto &item: j) {
		if (item.value("user_id", std::string()) == c.user_id && item.value("image_id", -1) == c.image_id) {
			return;
		}
	}
	j.push_back(c);
	atomic_write(collections_path_, j.dump(2));
}

std::map<std::string, int> Store::counts_per_user()
{
	std::lock_guard<std::mutex> lk(mutex_);
	json j = load_json_or_empty(collections_path_);
	std::map<std::string, int> m;
	for (auto &item: j) {
		std::string uid = item.value("user_id", std::string());
		if (uid.empty()) continue;
		m[uid] += 1;
	}
	return m;
}
