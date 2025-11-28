#pragma once

#include <format>

std::string time_to_string(size_t time, bool show_hours_if_zero = false) {
    size_t hours = time / 3600;
    time %= 3600;
    size_t minutes = time / 60;
    time %= 60;
    size_t seconds = time;

    std::string output;
    if (hours != 0 || show_hours_if_zero)
        output += std::format("{}:", hours);
    output += std::format("{:02}:{:02}", minutes, seconds);
    return output;
}

