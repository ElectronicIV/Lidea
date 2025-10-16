#include "src/CRUD/Audio.cpp"
#include "src/CRUD/Image.cpp"
#include "src/CRUD/Media.hpp"
#include "src/CRUD/User.cpp"
#include "src/CRUD/Video.cpp"
#include <memory>
#include <string>

#pragma GCC diagnostic push
#pragma once

#include "database.hpp"

using namespace sqlite_orm;

Database::Database(std::string filename): file(filename) {
    std::shared_ptr<decltype(initStorage(file))> tmpDb;
    db = tmpDb;
    audio = DbAudio(db);
    image = DbImage(db);
    user = DbUser(db);
    video = DbVideo(db);
}

std::shared_ptr<decltype(initStorage(""))> createDB(std::string file) {
    std::shared_ptr<decltype(initStorage(file))> db;
    db->sync_schema();
    return db;
}