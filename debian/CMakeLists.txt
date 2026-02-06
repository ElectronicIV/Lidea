cmake_minimum_required(VERSION 3.20)
project(lidea VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---- RPATH handling (important for Debian packages) ----
set(CMAKE_SKIP_BUILD_RPATH FALSE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH FALSE)
set(CMAKE_INSTALL_RPATH "")
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH FALSE)


# Enable multithreading for all builds
if(NOT DEFINED CMAKE_BUILD_PARALLEL_LEVEL)
    include(ProcessorCount)
    ProcessorCount(N)
    set(CMAKE_BUILD_PARALLEL_LEVEL ${N})
endif()

# ---- Compiler flags ----
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -DDEBUG_MODE")

# ---- Dependencies ----
find_package(PkgConfig REQUIRED)

# GTK / GStreamer / SQLite via pkg-config
pkg_check_modules(GTKMM REQUIRED gtkmm-4.0)
pkg_check_modules(GSTREAMER REQUIRED gstreamer-1.0)
pkg_check_modules(GSTREAMER REQUIRED gstreamer-pbutils-1.0)
pkg_check_modules(SQLITE3 REQUIRED sqlite3)

# CMake-managed libraries (available in nixpkgs)
find_package(OpenSSL REQUIRED)
find_package(CURL REQUIRED)
find_package(cpr CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
# sqlite_orm is header-only, find it via pkg-config
find_path(SQLITE_ORM_INCLUDE_DIR sqlite_orm/sqlite_orm.h)

# Find header paths directly for compile_commands.json
find_path(CPR_INCLUDE_PATH cpr/cpr.h)
find_path(NLOHMANN_INCLUDE_PATH nlohmann/json.hpp)
find_path(CURL_INCLUDE_PATH curl/curl.h)
find_path(SQLITE3_INCLUDE_PATH sqlite3.h)

# ---- Sources ----
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "../src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

# ---- Include paths ----
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/../src
    ${CMAKE_SOURCE_DIR}/../include
    ${GTKMM_INCLUDE_DIRS}
    ${GSTREAMER_INCLUDE_DIRS}
    ${SQLITE3_INCLUDE_DIRS}
    ${SQLITE_ORM_INCLUDE_DIR}
)

# ---- Compiler warnings ----
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Winit-self
    -Wshadow -Wstrict-overflow=2 -Wundef -Wunreachable-code
    -Wwrite-strings -pedantic --param max-inline-insns-single=200
    ${GTKMM_CFLAGS_OTHER}
    ${GSTREAMER_CFLAGS_OTHER}
    ${SQLITE3_CFLAGS_OTHER}
)

# ---- Linking ----
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${GTKMM_LIBRARIES}
    ${GSTREAMER_LIBRARIES}
    ${SQLITE3_LIBRARIES}
    CURL::libcurl
    OpenSSL::SSL
    OpenSSL::Crypto
    cpr::cpr
    nlohmann_json::nlohmann_json
)

# ---- Inject project root path into code ----
target_compile_definitions(${PROJECT_NAME} PRIVATE
    PROJECT_ROOT_PATH="${CMAKE_SOURCE_DIR}"
)

# ---- Installation ----
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# ---- Custom targets ----
add_custom_target(debug
    COMMAND ${CMAKE_COMMAND} -DCMAKE_BUILD_TYPE=Debug ${CMAKE_SOURCE_DIR}
    COMMAND ${CMAKE_COMMAND} --build . -- -j
    COMMENT "Building in debug mode with DEBUG_MODE defined"
)

add_custom_target(re
    COMMAND ${CMAKE_COMMAND} --build . --target clean
    COMMAND ${CMAKE_COMMAND} --build . --target all -- -j
)

add_custom_target(fix_compile_commands
    COMMAND python3 ${CMAKE_SOURCE_DIR}/../fix_compile_commands.py "${CPR_INCLUDE_PATH}" "${NLOHMANN_INCLUDE_PATH}" "${SQLITE_ORM_INCLUDE_DIR}" "${CURL_INCLUDE_PATH}" "${SQLITE3_INCLUDE_PATH}"
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/..
    COMMENT "Patching compile_commands.json with missing includes"
)

add_dependencies(${PROJECT_NAME} fix_compile_commands)

# ---- CPack (MUST BE LAST) ----
include(InstallRequiredSystemLibraries)

set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_GENERATOR "DEB")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Louis Persin <louis.persin@epitech.eu>")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_GENERATE_SHLIBS ON)
set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA
    "${CMAKE_SOURCE_DIR}/postinst"
)

set(CPACK_DEBIAN_PACKAGE_DEPENDS
    "libgtkmm-4.0-0,
     libgstreamer1.0-0,
     libgstreamer-plugins-base1.0-0,
     libsqlite3-0,
     libcurl4,
     libssl3"
)


# Config template
install(FILES ../conf/lidea.json
    DESTINATION share/lidea
)

# GTK builder file
install(FILES ../layout/builder.ui
    DESTINATION share/lidea
)

# CSS
install(FILES ../layout/style.css
    DESTINATION share/lidea
)

include(CPack)
