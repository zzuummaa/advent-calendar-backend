#include "time_utils.hpp"

#include <string>

static constexpr const char* ISO_DATE_TIME_FORMAT = "%Y-%m-%dT%H:%M:%S+03:00";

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

std::ostream & operator<<(std::ostream &os, const DateTime &dt)
{
	return os << std::put_time(&dt, ISO_DATE_TIME_FORMAT);
}

DateTime moscow_date_time() {
	std::time_t t = std::time(nullptr);
	std::tm tm = gmtime_plus_offset(t, 3*3600);
	return tm;
}

std::string now_iso_moscow() {
	std::time_t t = std::time(nullptr);
	std::tm tm = gmtime_plus_offset(t, 3*3600);
	char buf[64];
	std::strftime(buf, sizeof(buf), ISO_DATE_TIME_FORMAT, &tm);
	return std::string(buf);
}

DateTime parse_iso_date_time(const std::string &date_str)
{
	std::tm tm{};
	strptime(date_str.c_str(), ISO_DATE_TIME_FORMAT, &tm);
	return tm;
}

int iso_date_time_diff_days(const DateTime& lhs, const DateTime& rhs)
{
	std::time_t lhs_time = std::mktime(&const_cast<DateTime &>(lhs));
	std::time_t rhs_time = std::mktime(&const_cast<DateTime &>(rhs));

	return std::difftime(lhs_time, rhs_time) / (24 * 60 * 60);
}
