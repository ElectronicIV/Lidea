#include <memory>

#include "Audio.hpp"

using namespace sqlite_orm;

int DbAudio::InsertAudio(Audio &newAudio) {
    return DB->insert<Audio>(newAudio);
}

void DbAudio::DeleteAudio(Audio &audio) {
    DB->remove<Audio>(audio.id);
}

std::vector<Audio> DbAudio::SelectAllAudios() {
    return DB->get_all<Audio>();
}

Audio DbAudio::SelectOneAudio(int audioId) {
    return DB->get<Audio>(audioId);
}

void DbAudio::UpdateAudio(Audio &audio) {
    DB->update(audio);
}