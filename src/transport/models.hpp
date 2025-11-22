#pragma once

#include <nlohmann/json.hpp>

#include <string>

using StatusType = int;

struct ErrorResponse {
	StatusType status;
	std::string error;
};

struct ImageResponse {
	StatusType status;
	int image_id;
	std::string image_url;
};

struct CollectionResponse {
	StatusType status;
	std::vector<ImageResponse> images;
};

struct LeaderboardResponse {
	StatusType status;
	std::map<std::string, int> score;
};

inline void to_json(nlohmann::json &j, const ErrorResponse &e)
{
	j = nlohmann::json{
		{"status", e.status},
		{"error", e.error}
	};
}

inline void from_json(const nlohmann::json &j, ErrorResponse &e)
{
	e.status = j.at("status").get<StatusType>();
	e.error = j.at("error").get<std::string>();
}

inline void to_json(nlohmann::json &j, const ImageResponse &i)
{
	if (i.status) {
		j = nlohmann::json {
			{"status", i.status},
			{"image_id", i.image_id},
			{"image_url", i.image_url}
		};
	} else {
		j = nlohmann::json {
			{"image_id", i.image_id},
			{"image_url", i.image_url}
		};
	}
}

inline void to_json(nlohmann::json &j, const CollectionResponse &c)
{
	nlohmann::json array = nlohmann::json::array();
	std::ranges::transform(c.images, std::back_inserter(array), to_json<ImageResponse>);

	j = nlohmann::json{
		{ "status", c.status },
		{"images", array }
	};
}

inline void to_json(nlohmann::json &j, const LeaderboardResponse &l)
{
	j = nlohmann::json{
		{ "status", l.status },
		{"score", l.score}
	};
}
