#include <future>
#include <memory>
#include <string>

#pragma GCC diagnostic push

#include "database.hpp"

using namespace sqlite_orm;

DbUser::DbUser(std::string file,
    std::shared_ptr<decltype(initStorage(file))> storage) {
    db = storage;
    filename = file;
    db->sync_schema();
}

void DbUser::InsertUser(User newUser) {
    db->insert<User>(newUser);
}

void DbUser::DeleteUser(User user) {
    db->remove<User>(user.id);
}

std::vector<User> DbUser::SelectAllUsers() {
    return db->get_all<User>();
}

User DbUser::SelectOneUser(int userId) {
    return db->get<User>(userId);
}

void DbUser::UpdateUser(User &user) {
    db->update(user);
}

void Database::InsertVideo(Video newVideo) {
    db.insert<Video>(newVideo);
}

void Database::DeleteVideo(Video video) {
    db.remove<Video>(video.id);
}

std::vector<Video> Database::SelectAllVideos() {
    return db.get_all<Video>();
}

Video Database::SelectOneVideo(int videoId) {
    return db.get<Video>(videoId);
}

void Database::UpdateVideo(Video &video) {
    db.update(video);
}

void Database::InsertImage(Image newImage) {
    db.insert<Image>(newImage);
}

void Database::DeleteImage(Image image) {
    db.remove<Video>(image.id);
}

std::vector<Image> Database::SelectAllImages() {
    return db.get_all<Image>();
}

Image Database::SelectOneImage(int imageId) {
    return db.get<Image>(imageId);
}

void Database::UpdateImage(Image &image) {
    db.update(image);
}

void Database::InsertAudio(Audio newAudio) {
    db.insert<Audio>(newAudio);
}

void Database::DeleteAudio(Audio audio) {
    db.remove<Audio>(audio.id);
}

std::vector<Audio> Database::SelectAllAudios() {
    return db.get_all<Audio>();
}

Audio Database::SelectOneAudio(int audioId) {
    return db.get<Audio>(audioId);
}

void Database::UpdateAudio(Audio &audio) {
    db.update(audio);
}