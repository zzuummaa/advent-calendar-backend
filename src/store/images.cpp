#include "store/images.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

static std::string images_dir(const std::string &data_dir) {
	return data_dir + "/images";
}

std::string get_image_url(int id)
{
	return "/images/" + std::to_string(id) + ".png";
}

bool image_file_exists(const std::string &data_dir, int id) {
	std::string p = images_dir(data_dir) + "/" + std::to_string(id) + ".png";
	return fs::exists(p) && fs::is_regular_file(p);
}

std::string read_image_binary(const std::string &data_dir, int id) {
	std::string p = images_dir(data_dir) + "/" + std::to_string(id) + ".png";
	std::ifstream ifs(p, std::ios::binary);
	std::ostringstream oss;
	oss << ifs.rdbuf();
	return oss.str();
}
