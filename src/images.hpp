#pragma once

#include <string>

bool image_file_exists(const std::string &data_dir, int id);

std::string read_image_binary(const std::string &data_dir, int id);