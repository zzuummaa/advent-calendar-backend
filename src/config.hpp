#pragma once

#include "time_utils.hpp"

#include <string>

// Simple config loader from env or defaults
struct Config {
	std::string host = "0.0.0.0";
	int port = 8080;
	std::string data_dir = "./data";
	DateTime start_date = DateTime{.tm_mday = 1, .tm_mon = 11, .tm_year = 2025 - 1900};
};

const Config& config_global();

void config_print(const Config&);

void config_parse_env();

void parse_args(int argc, char **argv);
