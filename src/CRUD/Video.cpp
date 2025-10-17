#include <memory>

#include "Video.hpp"

using namespace sqlite_orm;

int DbVideo::InsertVideo(Video newVideo) {
    return DB->insert<Video>(newVideo);
}

void DbVideo::DeleteVideo(Video user) {
    DB->remove<Video>(user.id);
}

std::vector<Video> DbVideo::SelectAllVideos() {
    return DB->get_all<Video>();
}

Video DbVideo::SelectOneVideo(int userId) {
    return DB->get<Video>(userId);
}

void DbVideo::UpdateVideo(Video &user) {
    DB->update(user);
}