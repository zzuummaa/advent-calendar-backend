#include "time_utils.hpp"

#include <ctime>
#include <string>

static std::tm gmtime_plus_offset(time_t t, int offset_seconds) {
	t += offset_seconds;
	std::tm tm{};
#if defined(_WIN32)
	gmtime_s(&tm, &t);
#else
	gmtime_r(&t, &tm);
#endif
	return tm;
}

int moscow_day() {
	std::time_t t = std::time(nullptr);
	std::tm tm = gmtime_plus_offset(t, 3*3600);
	return tm.tm_mday;
}

int moscow_month() {
	std::time_t t = std::time(nullptr);
	std::tm tm = gmtime_plus_offset(t, 3*3600);
	return tm.tm_mon + 1; // tm_mon is 0-based
}

std::string now_iso_moscow() {
	std::time_t t = std::time(nullptr);
	std::tm tm = gmtime_plus_offset(t, 3*3600);
	char buf[64];
	std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S+03:00", &tm);
	return std::string(buf);
}
