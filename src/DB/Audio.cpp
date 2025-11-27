#include <cstddef>
#include <memory>
#include <nlohmann/json.hpp>
#include <optional>
#include <vector>

#include "Audio.hpp"
#include "Schema.hpp"
#include "Logger.hpp"

using namespace sqlite_orm;

DbAudio::DbAudio() : TADB_conn("https://www.theaudiodb.com/api/v1/json/2") {};

std::optional<int> DbAudio::InsertAudio(const std::string newAudio) {
    auto data = TADB_conn.searchMusicByName(newAudio, "Linkin Park");

    if (!data || !data->contains("strArtist") || (*data)["strArtist"].is_null()) {
        LOG_ERROR("No track found for: {}", newAudio);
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

    std::vector<Audio> content = DB->get_all<Audio>();
    for (size_t i = 0; i < content.size(); i++)
        if (content[i].name == newAud.name)
            return content[i].id;

    return DB->insert<Audio>(newAud);
}
