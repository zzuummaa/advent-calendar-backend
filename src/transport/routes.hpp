#pragma once

#include "store/file_store.hpp"

#include <httplib.h>

#include <string>

extern void setup_routes(httplib::Server &svr, FileStore& store, const std::string &data_dir);
