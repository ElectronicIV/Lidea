#pragma once

class Logger {
};

extern Logger LOG;

#if defined(DEBUG_MODE)
    #include <print>

    namespace {
        #define RED    "\x1b[31m"
        #define YELLOW "\x1b[33m"
        #define CYAN   "\x1b[36m"
        #define RESET  "\x1b[0m"

        __attribute__((noinline)) constexpr std::string_view make_project_path(std::string_view full_path) {
        #ifdef PROJECT_ROOT_PATH
            constexpr std::string_view root = PROJECT_ROOT_PATH;
            const size_t pos = full_path.find(root);
            if (pos == std::string_view::npos)
                return full_path;
            return full_path.substr(pos + root.size());
        #else
            return full_path; // fallback if macro missing
        #endif
        }

        #define STRINGIFY(x) #x
        #define MTS(x) STRINGIFY(x) // macro to string

        #define BASE(s)  " {}:" MTS(__LINE__) " -> " RESET s "\n", make_project_path(__FILE__)
        #define INFO(s)  CYAN   "[INFO] " BASE(s)
        #define WARN(s)  YELLOW "[WARN] " BASE(s)
        #define ERROR(s) RED    "[ERROR]" BASE(s)
    }

    // \n needs to be added manually to format strings
    #define LOG_PDEBUG(s, ...) std::print(stderr, s, __VA_ARGS__)
    // \n needs to be added manually to format strings
    #define LOG_DEBUG(s)       std::print(stderr, s)

    #define LOG_PINFO(s, ...)  LOG_PDEBUG(INFO(s), __VA_ARGS__)
    #define LOG_INFO(s)        LOG_DEBUG(INFO(s))
    #define LOG_PWARN(s, ...)  LOG_PDEBUG(WARN(s), __VA_ARGS__)
    #define LOG_WARN(s)        LOG_DEBUG(WARN(s))
    #define LOG_PERROR(s, ...) LOG_PDEBUG(ERROR (s), __VA_ARGS__)
    #define LOG_ERROR(s)       LOG_DEBUG(ERROR (s))
#else
    #define LOG_PINFO(s, ...)
    #define LOG_INFO(s)
    #define LOG_PWARN(s, ...)
    #define LOG_WARN(s)
    #define LOG_PERROR(s, ...)
    #define LOG_ERROR(s)
#endif
