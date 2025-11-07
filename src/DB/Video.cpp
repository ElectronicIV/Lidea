#include <cctype>
#include <cstddef>
#include <iostream>
#include <memory>
#include <nlohmann/json.hpp>
#include <optional>
#include "nlohmann/json_fwd.hpp"

#include "Video.hpp"
#include "Schema.hpp"

using namespace sqlite_orm;

DbVideo::DbVideo(): TMDB_conn(Connexion("https://api.themoviedb.org/3")) {};

std::optional<int> DbVideo::InsertVideoFromName(std::string newVideo) {
    auto data = TMDB_conn.searchFilmByName(newVideo);
    nlohmann::json vid{};

    if (!data || !data->contains("results") || (*data)["results"].is_null())
        return std::nullopt;
    for (size_t i = 0; i < (*data)["results"].size(); i++) {
        std::string title = (*data)["results"].at(i).value("title", "");
        bool x = std::equal(
            title.begin(), title.end(),
            newVideo.begin(), newVideo.end(),
            [](unsigned char a, unsigned char b) {
                return std::tolower(a) == std::tolower(b);});
        if (x == true) {
            vid = (*data)["results"].at(i);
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

    std::vector<Video> content = SelectAllVideos();
    for (size_t i = 0; i < content.size(); i++)
        if (content[i].name == newVid.name)
            return content[i].id;

    return DB->insert<Video>(newVid);
}

void DbVideo::DeleteVideo(Video &video) {
    DB->remove<Video>(video.id);
}

std::vector<Video> DbVideo::SelectAllVideos() {
    return DB->get_all<Video>();
}

Video DbVideo::SelectOneVideo(int videoId) {
    return DB->get<Video>(videoId);
}

void DbVideo::UpdateVideo(Video &video) {
    DB->update(video);
}
