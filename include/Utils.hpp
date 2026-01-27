#pragma once

#include <format>
#include <memory>

namespace utils {

inline std::string
time_to_string(size_t time, bool show_hours_if_zero = false) {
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

template <typename T>
inline std::shared_ptr<T>
make_global(std::weak_ptr<T> &global_ptr, std::shared_ptr<T> ptr) {
    global_ptr = ptr;
    return ptr;
}

template <typename T, typename... Args>
inline std::shared_ptr<T>
make_global(std::weak_ptr<T> &global_ptr, Args &&...args) {
    std::shared_ptr<T> ptr = std::make_shared<T>(std::forward<Args>(args)...);
    global_ptr             = ptr;
    return ptr;
}

} // namespace utils