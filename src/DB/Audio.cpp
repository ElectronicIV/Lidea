#include <cstddef>
#include <memory>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>

#include "Globals.hpp"
#include "Logger.hpp"

#include "Audio.hpp"
#include "Schema.hpp"

using namespace sqlite_orm;

namespace DB {

/**
 * @brief create new audio file
 *
 * @param newAudioUri uri of the audio
 * @param writer person who wrote the audio
 * @return std::optional<Audio> audio that was created
 */
std::optional<Audio>
DbAudio::CreateAudio(const std::string &newAudioUri, const std::string &writer) {
    size_t pos = newAudioUri.find_last_of('/');
    size_t ext = newAudioUri.find(".mp3");
    std::string newAudio;
    if (pos == ext)
        newAudio = newAudioUri;
    else
        newAudio = newAudioUri.substr(pos, ext);

    std::shared_ptr<APIClient> api_client = API_CLIENT.lock();
    if (!api_client) {
        LOG_ERROR("API client is not available.");
        return std::nullopt;
    }
    std::optional<nlohmann::json> data = api_client->searchMusicByName(newAudio, writer);
    if (!data) {
        LOG_ERROR("No data returned for: {}", newAudio);
        return std::nullopt;
    }
    if (!data->contains("strArtist") || (*data)["strArtist"].is_null()) {
        LOG_ERROR("No track found for: {}", newAudio);
        return std::nullopt;
    }

    std::string description  = data->value("strBiographyEN", "");
    std::string release_date = data->value("intYearReleased", "");
    Audio newAud             = { 1,     newAudio,     description, newAudioUri, true,     0,
                                 false, release_date, 0,           "en",        "action", "" };

    int count = DB->count<Audio>(where(c(&Audio::name) == newAud.name));
    if (count == 0)
        return newAud;
    return std::nullopt;
}

} // namespace DB
