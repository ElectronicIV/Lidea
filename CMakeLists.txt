cmake_minimum_required(VERSION 3.20)
project(lidea LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Store original flags
set(ORIGINAL_CXX_FLAGS ${CMAKE_CXX_FLAGS})

# Temporarily disable warnings as errors for dependencies
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-error")

# Compiler flags from flags.mk
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "-g")

# Find required packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM REQUIRED gtkmm-4.0)
pkg_check_modules(GSTREAMER REQUIRED gstreamer-1.0)
pkg_check_modules(GSTGTK4 REQUIRED gstgtk4)
pkg_check_modules(SQLITE3 REQUIRED sqlite3)
pkg_check_modules(CURL REQUIRED libcurl)
pkg_check_modules(OPENSSL REQUIRED openssl)

# Find or fetch cpr
find_package(cpr CONFIG QUIET)
if(NOT cpr_FOUND)
    include(FetchContent)
    FetchContent_Declare(cpr
        GIT_REPOSITORY https://github.com/libcpr/cpr.git
        GIT_TAG 1.10.5
    )
    set(CPR_USE_SYSTEM_CURL ON CACHE BOOL "" FORCE)
    set(CPR_FORCE_USE_SYSTEM_CURL ON CACHE BOOL "" FORCE)
    set(BUILD_CPR_TESTS OFF CACHE BOOL "" FORCE)
    set(CPR_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(cpr)
endif()

# Find or fetch nlohmann_json
find_package(nlohmann_json CONFIG QUIET)
if(NOT nlohmann_json_FOUND)
    include(FetchContent)
    FetchContent_Declare(json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.11.3
    )
    FetchContent_MakeAvailable(json)
endif()

# Fetch sqlite_orm
FetchContent_Declare(sqlite_orm
    GIT_REPOSITORY https://github.com/fnc12/sqlite_orm.git
    GIT_TAG v1.8.2
)
FetchContent_MakeAvailable(sqlite_orm)

# Restore original flags and add project-specific warnings
set(CMAKE_CXX_FLAGS ${ORIGINAL_CXX_FLAGS})

# Collect source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Add project-specific compiler options
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Winit-self -Winline -Wredundant-decls
    -Wshadow -Wstrict-overflow=2 -Wundef -Wunreachable-code
    -Wwrite-strings -pedantic --param max-inline-insns-single=200
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${GTKMM_INCLUDE_DIRS}
    ${GSTREAMER_INCLUDE_DIRS}
    ${GSTGTK4_INCLUDE_DIRS}
    ${SQLITE3_INCLUDE_DIRS}
    ${CURL_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIRS}
)

# Link directories
target_link_directories(${PROJECT_NAME} PRIVATE
    ${GTKMM_LIBRARY_DIRS}
    ${GSTREAMER_LIBRARY_DIRS}
    ${GSTGTK4_LIBRARY_DIRS}
    ${SQLITE3_LIBRARY_DIRS}
    ${CURL_LIBRARY_DIRS}
    ${OPENSSL_LIBRARY_DIRS}
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${GTKMM_LIBRARIES}
    ${GSTREAMER_LIBRARIES}
    ${GSTGTK4_LIBRARIES}
    ${SQLITE3_LIBRARIES}
    ${CURL_LIBRARIES}
    ${OPENSSL_LIBRARIES}
    cpr::cpr
    nlohmann_json::nlohmann_json
    sqlite_orm::sqlite_orm
)

# Add pkg-config compile options
target_compile_options(${PROJECT_NAME} PRIVATE
    ${GTKMM_CFLAGS_OTHER}
    ${GSTREAMER_CFLAGS_OTHER}
    ${GSTGTK4_CFLAGS_OTHER}
    ${SQLITE3_CFLAGS_OTHER}
    ${CURL_CFLAGS_OTHER}
    ${OPENSSL_CFLAGS_OTHER}
)
