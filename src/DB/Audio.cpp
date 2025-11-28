#include <cstddef>
#include <memory>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>

#include "Audio.hpp"
#include "Globals.hpp"
#include "Schema.hpp"
#include "Logger.hpp"

using namespace sqlite_orm;

std::optional<Audio> DbAudio::CreateAudio(const std::string &newAudioUri, const std::string& writer) {
    size_t pos = newAudioUri.find_last_of('/');
    size_t ext = newAudioUri.find(".mp3");
    std::string newAudio;
    if (pos == ext)
        newAudio = newAudioUri;
    else
        newAudio = newAudioUri.substr(pos, ext);
    auto data = API_CLIENT->searchMusicByName(newAudio, writer);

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
        newAudioUri,
        true,
        0,
        false,
        release_date,
        0,
        "en",
        "action",
        ""
    };

    int count = DB->count<Audio>(where(c(&Audio::name) == newAud.name));
    if (count == 0)
        return newAud;
    return std::nullopt;
}
