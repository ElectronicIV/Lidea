#include <memory>

#include "Audio.hpp"

using namespace sqlite_orm;

int DbAudio::InsertAudio(Audio newAudio) {
    return DB->insert<Audio>(newAudio);
}

void DbAudio::DeleteAudio(Audio user) {
    DB->remove<Audio>(user.id);
}

std::vector<Audio> DbAudio::SelectAllAudios() {
    return DB->get_all<Audio>();
}

Audio DbAudio::SelectOneAudio(int userId) {
    return DB->get<Audio>(userId);
}

void DbAudio::UpdateAudio(Audio &user) {
    DB->update(user);
}