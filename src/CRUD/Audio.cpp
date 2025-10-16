#include <memory>
#include <string>

#pragma GCC diagnostic push
#pragma once

#include "Audio.hpp"

using namespace sqlite_orm;

DbAudio::DbAudio(std::string file,
    std::shared_ptr<decltype(initStorage(file))> storage) {
    db = storage;
    filename = file;
}

void DbAudio::InsertAudio(Audio newAudio) {
    db->insert<Audio>(newAudio);
}

void DbAudio::DeleteAudio(Audio user) {
    db->remove<Audio>(user.id);
}

std::vector<Audio> DbAudio::SelectAllAudios() {
    return db->get_all<Audio>();
}

Audio DbAudio::SelectOneAudio(int userId) {
    return db->get<Audio>(userId);
}

void DbAudio::UpdateAudio(Audio &user) {
    db->update(user);
}