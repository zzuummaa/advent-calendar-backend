#pragma once

#include <string>

std::string get_image_url(int id);

bool image_file_exists(const std::string &data_dir, int id);

std::string read_image_binary(const std::string &data_dir, int id);