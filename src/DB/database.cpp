#include <filesystem>
#include <format>
#include <memory>
#include <string>

#include "Logger.hpp"

#include "Schema.hpp"
#include "database.hpp"

using namespace sqlite_orm;

namespace DB {

std::unique_ptr<decltype(initStorage(""))> DB; // NOLINT(readability-identifier-length)

/**
 * @brief Create a db object
 *
 * @return Database databse object
 */
Database
Database::create_db() {
    Database database = Database();
    if (DB->count<Category>() == 0) {
        char *home_path = std::getenv("HOME");
        if (home_path == nullptr)
            LOG_ERROR("Could not get HOME environment variable");
        else {
            Category cat = Category{ 0,
                                     "Movies",
                                     "video-x-generic",
                                     true,
                                     std::format("file://{}/Videos", home_path) };
            DB->insert<Category>(cat);
        }
    }
    return database;
}
/**
 * @brief Construct a new Database:: Database object
 *
 * @param filename file linked to the database
 */
Database::Database() {
    char *home = std::getenv("HOME");
    if (home == nullptr)
        throw std::runtime_error("HOME not set");

    std::filesystem::path path = home;
    path /= ".local/share/lidea/lidea.db";

    std::filesystem::create_directories(path.parent_path());
    _path = path;
    DB    = std::make_unique<decltype(initStorage(""))>(initStorage(path.string()));
    DB->sync_schema();
    audio = DbAudio();
    image = DbImage();
    video = DbVideo();
}

} // namespace DB
