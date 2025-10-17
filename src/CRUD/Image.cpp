#include "Image.hpp"

using namespace sqlite_orm;

int DbImage::InsertImage(Image newImage) {
    return DB->insert<Image>(newImage);
}

void DbImage::DeleteImage(Image user) {
    DB->remove<Image>(user.id);
}

std::vector<Image> DbImage::SelectAllImages() {
    return DB->get_all<Image>();
}

Image DbImage::SelectOneImage(int userId) {
    return DB->get<Image>(userId);
}

void DbImage::UpdateImage(Image &user) {
    DB->update(user);
}