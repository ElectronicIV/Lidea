#include <memory>
#include <string>
#include <utility>

#include "database.hpp"
#include "Schema.hpp"

using namespace sqlite_orm;

std::unique_ptr<decltype(initStorage(""))> fullDB = nullptr;

Database create_db() {
    std::string home_path = std::getenv("HOME");
    Database database("app.db");
    if (fullDB->count<Category>() == 0) {
        Category cat = Category{
            0,
            "Movies",
            "video-x-generic",
            true,
            "file://" + home_path + "/Videos"
        };
        DB->insert<Category>(cat);
    }
    return database;
}

Database::Database(std::string filename): file(std::move(filename)) {
    DB = std::make_unique<decltype(initStorage(""))>(initStorage(file));
    DB->sync_schema();
    audio = DbAudio();
    image = DbImage();
    video = DbVideo();
}

Database::~Database() = default;
