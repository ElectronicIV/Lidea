#include <memory>
#include <string>

#pragma GCC diagnostic push

#include "database.hpp"

using namespace sqlite_orm;

Database::Database(std::string filename): file(filename) {
    std::shared_ptr<decltype(initStorage(file))> tmpDb;
    db = tmpDb;
    db->sync_schema();
    audio = DbAudio(db);
    image = DbImage(db);
    user = DbUser(db);
    video = DbVideo(db);
}
