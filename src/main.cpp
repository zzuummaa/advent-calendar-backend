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
    std::cout << "Start date and time: " << global_config().start_date << std::endl;

    // Ensure data dirs exist
    fs::create_directories(global_config().data_dir + "/images");

    FileStore store(global_config().data_dir);
    Server server;

    setup_routes(server, store, global_config().data_dir);

    std::cout << "Starting server on " << global_config().host << ":" << global_config().port << " ..." << std::endl;
    server.listen(global_config().host, global_config().port);

    return 0;
}
