#include "nlohmann/json_fwd.hpp"
#include <cstddef>
#include <nlohmann/json.hpp>
#include <optional>

#include "Globals.hpp"
#include "Schema.hpp"
#include "Video.hpp"

using namespace sqlite_orm;

namespace DB {

/**
 * @brief create a new video object
 *
 * @param newVideoURI uri of the video
 * @return std::optional<Video> video object
 */
std::optional<Video>
DbVideo::InsertVideoFromName(std::string &newVideoURI) {
    size_t pos = newVideoURI.find_last_of('/');
    size_t ext = newVideoURI.find(".mp3");
    std::string newVideo;
    if (pos == ext)
        newVideo = newVideoURI;
    else
        newVideo = newVideoURI.substr(pos, ext);

    std::shared_ptr<APIClient> api_client = API_CLIENT.lock();
    if (!api_client)
        return std::nullopt;
    std::optional<nlohmann::json> data = api_client->searchFilmByName(newVideo);
    if (!data)
        return std::nullopt;

    if (!data->is_object() || !data->contains("results"))
        return std::nullopt;
    const nlohmann::json &results = (*data)["results"];
    if (results.is_null() || !results.is_array() || results.empty())
        return std::nullopt;
    nlohmann::json video_data;
    for (const nlohmann::json &entry : results) {
        std::string title = entry.value("title", "");
        bool equ          = std::ranges::equal(
            title.begin(),
            title.end(),
            newVideo.begin(),
            newVideo.end(),
            [](unsigned char fst, unsigned char snd) {
                return std::tolower(fst) == std::tolower(snd);
            }
        );
        if (equ) {
            video_data = entry;
            break;
        }
    }
    std::string overview          = video_data.value("overview", "");
    bool adult                    = video_data.value("adult", false);
    std::string release_date      = video_data.value("release_date", "");
    std::string original_language = video_data.value("original_language", "");
    std::string poster            = video_data.value("poster_path", "");
    std::vector<char> posterVec(poster.begin(), poster.end());

    Video newVid = { 1, newVideo,          overview, "",    true, 0,        adult, release_date,
                     0, original_language, "action", false, "",   posterVec };

    return newVid;
}

} // namespace DB
