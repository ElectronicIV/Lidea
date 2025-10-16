#include <memory>
#include <string>

#pragma GCC diagnostic push
#pragma once

#include "Image.hpp"

using namespace sqlite_orm;

DbImage::DbImage(std::string file,
    std::shared_ptr<decltype(initStorage(file))> storage) {
    db = storage;
    filename = file;
}

void DbImage::InsertImage(Image newImage) {
    db->insert<Image>(newImage);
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