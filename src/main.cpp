#include "transport/routes.hpp"

#include "config.hpp"

#include <httplib.h>

#include <nlohmann/json.hpp>

#include <iostream>
#include <fstream>
#include <string>

using namespace httplib;
namespace fs = std::filesystem;
using json = nlohmann::json;

int main(int argc, char **argv) {
    config_parse_env();
    config_print(config_global());

    // Ensure data dirs exist
    fs::create_directories(config_global().data_dir + "/images");

    FileStore store(config_global().data_dir);
    Server server;

    setup_routes(server, store, config_global().data_dir);

    server.listen(config_global().host, config_global().port);

    return 0;
}
