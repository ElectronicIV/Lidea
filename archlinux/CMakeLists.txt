cmake_minimum_required(VERSION 3.20)
project(lidea VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---- Arch Linux: no RPATH embedding ----
set(CMAKE_SKIP_RPATH ON)

# ---- Compiler flags ----
add_compile_options(
    -Wall -Wextra -Wpedantic
    -Wshadow -Wundef -Wunreachable-code
    -Wwrite-strings -Winit-self
)

# ---- Dependencies ----
find_package(PkgConfig REQUIRED)

pkg_check_modules(GTKMM REQUIRED IMPORTED_TARGET gtkmm-4.0)
pkg_check_modules(GSTREAMER REQUIRED IMPORTED_TARGET gstreamer-1.0)
pkg_check_modules(GSTREAMER_PB REQUIRED IMPORTED_TARGET gstreamer-pbutils-1.0)
pkg_check_modules(SQLITE REQUIRED IMPORTED_TARGET sqlite)

find_package(OpenSSL REQUIRED)
find_package(CURL REQUIRED)
find_package(cpr REQUIRED)
find_package(nlohmann_json REQUIRED)

# Header-only library (Arch provides sqlite_orm headers)
find_path(SQLITE_ORM_INCLUDE_DIR
    NAMES sqlite_orm/sqlite_orm.h
    PATHS /usr/include
    REQUIRED
)

# ---- Sources ----
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/../src/*.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

# ---- Include paths ----
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/../src
    ${CMAKE_SOURCE_DIR}/../include
    ${SQLITE_ORM_INCLUDE_DIR}
)

# ---- Linking ----
target_link_libraries(${PROJECT_NAME} PRIVATE
    PkgConfig::GTKMM
    PkgConfig::GSTREAMER
    PkgConfig::GSTREAMER_PB
    PkgConfig::SQLITE
    CURL::libcurl
    OpenSSL::SSL
    OpenSSL::Crypto
    cpr::cpr
    nlohmann_json::nlohmann_json
)

# ---- Compile definitions ----
target_compile_definitions(${PROJECT_NAME} PRIVATE
    PROJECT_ROOT_PATH="/usr/share/lidea"
)

# ---- Installation (Arch filesystem layout) ----
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

install(FILES ../conf/lidea.json
    DESTINATION share/lidea
)

install(FILES ../layout/builder.ui
    DESTINATION share/lidea
)

install(FILES ../layout/style.css
    DESTINATION share/lidea
)
