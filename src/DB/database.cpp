#include <format>
#include <memory>
#include <string>

#include "Logger.hpp"

#include "database.hpp"
#include "Schema.hpp"

using namespace sqlite_orm;

std::unique_ptr<decltype(initStorage(""))> DB; // NOLINT(readability-identifier-length)

Database create_db() {
    Database database("app.db");
    if (DB->count<Category>() == 0) {
        char *home_path = std::getenv("HOME");
        if (home_path == nullptr)
            LOG_ERROR("Could not get HOME environment variable");
        else {
            Category cat = Category{
                0,
                "Movies",
                "video-x-generic",
                true,
                std::format("file://{}/Videos", std::string(home_path))
            };
            DB->insert<Category>(cat);
        }
    }
    return database;
}

Database::Database(const std::filesystem::path &filename) {
    DB = std::make_unique<decltype(initStorage(""))>(initStorage(filename));
    DB->sync_schema();
    audio = DbAudio();
    image = DbImage();
    video = DbVideo();
}

Database::~Database() = default;
