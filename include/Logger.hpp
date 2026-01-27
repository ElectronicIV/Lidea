#pragma once

#include <cstddef>
#include <filesystem>
#include <print>
#include <string_view>

#include <glibmm.h>

#define RED "\x1b[31m"
#define ORANGE "\x1b[35m"
#define YELLOW "\x1b[33m"
#define CYAN "\x1b[36m"
#define RESET "\x1b[0m"

#define _STRINGIFY(x) #x
#define _MTS(x) _STRINGIFY(x) // macro to string

#define _LOG_BASE __FILE_NAME__ ":" _MTS(__LINE__) " -> " RESET
#define _LOG_INFO CYAN "[INFO]  " _LOG_BASE
#define _LOG_WARN YELLOW "[WARN]  " _LOG_BASE
#define _LOG_ERROR RED "[ERROR] " _LOG_BASE

// \n needs to be added manually to format strings
#define LOG_PRINT(...) std::print(stderr, __VA_ARGS__)
#define LOG_PRINTLN(...) std::println(stderr, __VA_ARGS__)

#define LOG_INFO(...) LOG_PRINTLN(_LOG_INFO __VA_ARGS__)
#define LOG_WARN(...) LOG_PRINTLN(_LOG_WARN __VA_ARGS__)
#define LOG_ERROR(...) LOG_PRINTLN(_LOG_ERROR __VA_ARGS__)

#if defined(DEBUG_MODE)
#define _LOG_DEBUG ORANGE "[DEBUG] " _LOG_BASE
#define LOG_DEBUG(...) LOG_PRINTLN(_LOG_DEBUG __VA_ARGS__)
#else
#define LOG_DEBUG(...)
#endif

// std::format support for guint and Glib::ustring
template <> struct std::formatter<Glib::ustring> {
    static constexpr auto
    parse(std::format_parse_context &ctx) {
        return ctx.begin();
    }

    static auto
    format(const Glib::ustring &value, std::format_context &ctx) {
        return std::format_to(ctx.out(), "{}", value.raw());
    }
};

// std::format support for std::filesystem::path
template <> struct std::formatter<std::filesystem::path> {
    static constexpr auto
    parse(std::format_parse_context &ctx) {
        return ctx.begin();
    }

    static auto
    format(const std::filesystem::path &value, std::format_context &ctx) {
        return std::format_to(ctx.out(), "{}", value.string());
    }
};

template <typename T>
inline void
log_assert(std::string_view file, size_t line, std::string_view ptr_name, Glib::RefPtr<T> ptr) {
    if (!ptr) {
        std::println(
            stderr,
            RED "[ERROR] {}:{} -> Assertion failed: {} = {}\n" RESET,
            file,
            line,
            ptr_name,
            ptr
        );
        std::abort();
    }
}

inline void
log_assert(std::string_view file, size_t line, std::string_view ptr_name, void *ptr) {
    if (ptr == nullptr) {
        std::println(
            stderr,
            RED "[ERROR] {}:{} -> Assertion failed: {} = {}\n" RESET,
            file,
            line,
            ptr_name,
            ptr
        );
        std::abort();
    }
}

#define LOG_ASSERT(p) log_assert(__FILE_NAME__, __LINE__, #p, p)
