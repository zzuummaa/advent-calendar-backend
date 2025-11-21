#include "routes.hpp"

#include <httplib.h>

#include <nlohmann/json.hpp>

#include <iostream>
#include <fstream>
#include <string>

using namespace httplib;
namespace fs = std::filesystem;
using json = nlohmann::json;

// Simple config loader from env or defaults
struct Config {
    std::string host = "0.0.0.0";
    int port = 8080;
    std::string data_dir = "./data";
};

int main(int argc, char **argv) {
    Config cfg;
    // Optionally read env vars
    const char *env_port = std::getenv("NY_SERVER_PORT");
    if (env_port) cfg.port = std::atoi(env_port);
    const char *env_data = std::getenv("NY_DATA_DIR");
    if (env_data) cfg.data_dir = std::string(env_data);

    // Ensure data dirs exist
    fs::create_directories(cfg.data_dir + "/images");

    Store store(cfg.data_dir);
    Server server;

    setup_routes(server, store, cfg.data_dir);

    std::cout << "Starting server on " << cfg.host << ":" << cfg.port << " ..." << std::endl;
    server.listen(cfg.host, cfg.port);

    return 0;
}
