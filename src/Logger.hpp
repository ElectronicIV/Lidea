#pragma once

#include <string_view>
#if defined(DEBUG_MODE)
    #include <print>

    #define RED    "\x1b[31m"
    #define ORANGE "\x1b[35m"
    #define YELLOW "\x1b[33m"
    #define CYAN   "\x1b[36m"
    #define RESET  "\x1b[0m"

    #ifdef PROJECT_ROOT_PATH
        #define RELATIVE_FILE (&__FILE__[sizeof(PROJECT_ROOT_PATH) - 1])
    #else
        #define RELATIVE_FILE __FILE__
    #endif

    #define _STRINGIFY(x) #x
    #define _MTS(x) _STRINGIFY(x) // macro to string

    #define _LOG_BASE  __FILE_NAME__ ":" _MTS(__LINE__) " -> " RESET
    #define _LOG_DEBUG ORANGE "[DEBUG] " _LOG_BASE
    #define _LOG_INFO  CYAN   "[INFO] "  _LOG_BASE
    #define _LOG_WARN  YELLOW "[WARN] "  _LOG_BASE
    #define _LOG_ERROR RED    "[ERROR] " _LOG_BASE

    // \n needs to be added manually to format strings
    #define LOG_PRINT(...)   std::print(stderr, __VA_ARGS__)
    #define LOG_PRINTLN(...) std::println(stderr, __VA_ARGS__)

    #define LOG_DEBUG(...) LOG_PRINTLN(_LOG_DEBUG __VA_ARGS__)
    #define LOG_INFO(...)  LOG_PRINTLN(_LOG_INFO  __VA_ARGS__)
    #define LOG_WARN(...)  LOG_PRINTLN(_LOG_WARN  __VA_ARGS__)
    #define LOG_ERROR(...) LOG_PRINTLN(_LOG_ERROR __VA_ARGS__)

    #include <glibmm.h>
    template<typename T>
    inline void log_assert(std::string_view ptr_name, Glib::RefPtr<T> ptr) {
        if (!ptr) {
            LOG_ERROR("Assertion failed: {} = {}", ptr_name, (void *)ptr.get());
            std::abort();
        }
    }

    inline void log_assert(std::string_view ptr_name, void *ptr) {
        if (ptr == nullptr) {
            LOG_ERROR("Assertion failed: {} = {}", ptr_name, (void *)ptr);
            std::abort();
        }
    }

    #define LOG_ASSERT(p) log_assert(#p, p)
#else
    #define LOG_DEBUG(...)
    #define LOG_INFO(...)
    #define LOG_WARN(...)
    #define LOG_ERROR(...)
    #define LOG_ASSERT(p)
#endif
