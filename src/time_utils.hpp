#pragma once

#include <string>
#include <ctime>
#include <iomanip>

/**
 * tm_day: 1..31
 * tm_mon: 0..11
 */
using DateTime = std::tm;

std::ostream& operator<<(std::ostream& os, const DateTime& dt);

DateTime moscow_date_time();

std::string now_iso_moscow();

DateTime parse_iso_date_time(const std::string &date_str);

int iso_date_time_diff_days(const DateTime& lhs, const DateTime& rhs);