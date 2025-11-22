#include "config.hpp"

#include <functional>
#include <map>

using ArgValueHandler = void(Config& config, const char*);

Config GLOBAL_CONFIG;

static const std::map<const char*, std::function<ArgValueHandler>> arg_handlers = {
	{ "start-date", [](Config& config, const char* arg) { config.data_dir = arg; } }
};

const Config &global_config() { return GLOBAL_CONFIG; }

void parse_env()
{
	// Optionally read env vars
	const char *env_port = std::getenv("NY_SERVER_PORT");
	if (env_port) GLOBAL_CONFIG.port = std::atoi(env_port);
	const char *env_data = std::getenv("NY_DATA_DIR");
	if (env_data) GLOBAL_CONFIG.data_dir = std::string(env_data);
	const char *env_start_date = std::getenv("NY_START_DATE");
	if (env_start_date) GLOBAL_CONFIG.start_date = parse_iso_date_time(env_start_date);
}

void parse_args(int argc, char **argv)
{
	int i = 1;

	while (argc < i + 2) {
		// TODO

		i += 2;
	}
}
