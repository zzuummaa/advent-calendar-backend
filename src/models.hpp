#pragma once

#include <nlohmann/json.hpp>

#include <string>

// Доменные структуры: User и Claim (Collection item)

struct User {
	std::string user_id; // equals device_id in minimal design
	std::string device_id;
	std::string display_name;
	std::string created_at; // ISO timestamp, Moscow +03:00
};

struct Claim {
	std::string user_id; // device id
	int image_id;
	std::string claimed_at; // ISO timestamp
};

// to/from json for nlohmann::json
inline void to_json(nlohmann::json &j, const User &u)
{
	j = nlohmann::json{
		{"user_id", u.user_id},
		{"device_id", u.device_id},
		{"display_name", u.display_name},
		{"created_at", u.created_at}
	};
}

inline void from_json(const nlohmann::json &j, User &u)
{
	u.user_id = j.value("user_id", std::string());
	u.device_id = j.value("device_id", std::string());
	u.display_name = j.value("display_name", std::string());
	u.created_at = j.value("created_at", std::string());
}

inline void to_json(nlohmann::json &j, const Claim &c)
{
	j = nlohmann::json{
		{"user_id", c.user_id},
		{"image_id", c.image_id},
		{"claimed_at", c.claimed_at}
	};
}

inline void from_json(const nlohmann::json &j, Claim &c)
{
	c.user_id = j.value("user_id", std::string());
	c.image_id = j.value("image_id", -1);
	c.claimed_at = j.value("claimed_at", std::string());
}
