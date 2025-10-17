#include <memory>
#include <string>

#pragma GCC diagnostic push

#include "database.hpp"

using namespace sqlite_orm;

Database::Database(std::string filename): file(filename) {
    auto tmpDb = std::make_shared<decltype(initStorage(file))>(initStorage(file));
    db = tmpDb;
    db->sync_schema();
    audio = DbAudio(db);
    image = DbImage(db);
    user = DbUser(db);
    video = DbVideo(db);
}
