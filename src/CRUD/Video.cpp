#include <memory>
#include <string>

#pragma GCC diagnostic push

#include "Video.hpp"

using namespace sqlite_orm;

DbVideo::DbVideo(
    std::shared_ptr<decltype(initStorage(""))> storage) {
    db = storage;
}

int DbVideo::InsertVideo(Video newVideo) {
    return db->insert<Video>(newVideo);
}

void DbVideo::DeleteVideo(Video user) {
    db->remove<Video>(user.id);
}

std::vector<Video> DbVideo::SelectAllVideos() {
    return db->get_all<Video>();
}

Video DbVideo::SelectOneVideo(int userId) {
    return db->get<Video>(userId);
}

void DbVideo::UpdateVideo(Video &user) {
    db->update(user);
}