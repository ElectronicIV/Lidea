#include <memory>
#include <string>

#pragma GCC diagnostic push

#include "Image.hpp"

using namespace sqlite_orm;

DbImage::DbImage(
    std::shared_ptr<decltype(initStorage(""))> storage) {
    db = storage;
}

int DbImage::InsertImage(Image newImage) {
    return db->insert<Image>(newImage);
}

void DbImage::DeleteImage(Image user) {
    db->remove<Image>(user.id);
}

std::vector<Image> DbImage::SelectAllImages() {
    return db->get_all<Image>();
}

Image DbImage::SelectOneImage(int userId) {
    return db->get<Image>(userId);
}

void DbImage::UpdateImage(Image &user) {
    db->update(user);
}