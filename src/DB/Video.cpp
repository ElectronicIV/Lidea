#include <cstddef>
#include <nlohmann/json.hpp>
#include <optional>
#include "nlohmann/json_fwd.hpp"

#include "Globals.hpp"
#include "Video.hpp"
#include "Schema.hpp"

using namespace sqlite_orm;

std::optional<Video> DbVideo::InsertVideoFromName(std::string &newVideoURI) {
    size_t pos = newVideoURI.find_last_of('/');
    size_t ext = newVideoURI.find(".mp3");
    std::string newVideo;
    if (pos == ext)
        newVideo = newVideoURI;
    else
        newVideo = newVideoURI.substr(pos, ext);
    auto data = API_CLIENT->searchFilmByName(newVideo);
    nlohmann::json vid{};

    if (!data || !data->contains("results") || (*data)["results"].is_null())
        return std::nullopt;
    for (const auto & vide : (*data)["results"]) {
        std::string title = vide.value("title", "");
        bool equ = std::ranges::equal(
            title.begin(), title.end(),
            newVideo.begin(), newVideo.end(),
            [](unsigned char fst, unsigned char snd) {
                return std::tolower(fst) == std::tolower(snd);
            });
        if (equ) {
            vid = vide;
            break;
        }
    }
    std::string overview = vid.value("overview", "");
    bool adult = vid.value("adult", false);
    std::string release_date = vid.value("release_date", "");
    std::string original_language = vid.value("original_language", "");
    std::string poster = vid.value("poster_path", "");
    std::vector<char> posterVec(poster.begin(), poster.end());

    Video newVid = {
        1,
        newVideo,
        overview,
        "",
        true,
        0,
        adult,
        release_date,
        0,
        original_language,
        "action",
        false,
        "",
        posterVec
    };

    return newVid;
}
