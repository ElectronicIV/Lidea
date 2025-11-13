#include <memory>
#include <string>

#include "database.hpp"
#include "Schema.hpp"

using namespace sqlite_orm;

std::unique_ptr<decltype(initStorage(""))> DB = nullptr;

Database::Database(std::string filename): file(filename) {
    DB = std::make_unique<decltype(initStorage(""))>(initStorage(file));
    DB->sync_schema();
    audio = DbAudio();
    image = DbImage();
    video = DbVideo();
}

Database::~Database() = default;
