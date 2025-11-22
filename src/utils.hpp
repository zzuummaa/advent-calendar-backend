#pragma once

#include <nlohmann/json.hpp>

template<typename TModel>
nlohmann::json to_json(const TModel &model)
{
	nlohmann::json j;
	to_json(j, model);
	return j;
}

template<typename TModel>
TModel from_json(const nlohmann::json &j)
{
	TModel model;
	from_json(j, model);
	return model;
}
