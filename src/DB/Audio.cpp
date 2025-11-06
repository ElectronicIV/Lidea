#include <cstddef>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <optional>
#include <vector>

#include "Audio.hpp"
#include "Schema.hpp"

using namespace sqlite_orm;

DbAudio::DbAudio() : TADB_conn("https://www.theaudiodb.com/api/v1/json/2") {};

std::optional<int> DbAudio::InsertAudio(const std::string newAudio) {
    auto data = TADB_conn.searchMusicByName(newAudio, "Linkin Park");

    if (!data || !data->contains("strArtist") || (*data)["strArtist"].is_null()) {
        std::cerr << " No track found for: " << newAudio << std::endl;
        return std::nullopt;
    }

    std::string description = data->value("strBiographyEN", "");
    std::string release_date = data->value("intYearReleased", "");
    Audio newAud = {
        1,
        newAudio,
        description,
        "",
        true,
        0,
        false,
        release_date,
        0,
        "en",
        "action",
        ""
    };

    std::vector<Audio> content = SelectAllAudios();
    for (size_t i = 0; i < content.size(); i++)
        if (content[i].name == newAud.name)
            return content[i].id;

    return DB->insert<Audio>(newAud);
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
