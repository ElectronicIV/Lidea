#include <cctype>
#include <cstddef>
#include <memory>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include "nlohmann/json_fwd.hpp"

#include "Video.hpp"
#include "src/CRUD/Schema.hpp"

using namespace sqlite_orm;

DbVideo::DbVideo(): connex(Connexion()) {}; 

int DbVideo::InsertVideo(std::string newVideo) {
    nlohmann::json data = connex.searchFilmByName(newVideo);
    nlohmann::json vid{};

    if (data == nlohmann::json())
        std::runtime_error("fetch failed\n");
    for (size_t i = 0; i < data["results"].size(); i++) {
        bool x = std::equal( data["results"].at(i)["title"].begin(),
            data["results"].at(i)["title"].end(),
            newVideo.begin(), newVideo.end(), [](unsigned char a, unsigned char b) {
            return std::tolower(a) == std::tolower(b);});
        if (x == true)
            vid = data["results"].at(i);
    }
    Video newVid = {
        1,
        newVideo,
        data["overview"],
        "",
        true,
        0,
        data["adult"],
        data["release_date"],
        0,
        data["original_language"],
        "action",
        false,
        "",
        data["poster_path"]};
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