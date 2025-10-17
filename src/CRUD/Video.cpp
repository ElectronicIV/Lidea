#include <memory>

#include "Video.hpp"

using namespace sqlite_orm;

int DbVideo::InsertVideo(Video &newVideo) {
    return DB->insert<Video>(newVideo);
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