#pragma once

#include "models.hpp"

#include <map>
#include <string>
#include <vector>
#include <optional>

// Store class declaration: thread-safe JSON-backed store for users & claims
class FileStore {
public:
	// Construct with base data directory, e.g. "./data"
	explicit FileStore(const std::string &data_dir);

	FileStore(const FileStore&) = delete;
	FileStore(FileStore&&) = delete;

	FileStore& operator=(const FileStore&) = delete;
	FileStore& operator=(FileStore&&) = delete;

	// Users
	std::vector<User> list_users();

	std::optional<User> find_user_by_device(const std::string &device_id);

	// insert if missing
	void upsert_user(const User &user);

	// Claims
	std::vector<Claim> list_claims();

	std::vector<Claim> find_claims_by_user(const std::string &user_id);

	bool exists_claim(const std::string &user_id, int image_id);

	void add_claim(const Claim &c);

	// Aggregates
	std::map<std::string, int> counts_per_user();

private:
	std::string users_path_;
	std::string collections_path_;
	std::mutex mutex_; // protects file access
};

