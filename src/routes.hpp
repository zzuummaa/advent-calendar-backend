#pragma once

#include "store.hpp"

#include <httplib.h>

#include <string>

extern void setup_routes(httplib::Server &svr, Store& store, const std::string &data_dir);
