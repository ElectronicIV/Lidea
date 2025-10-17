#include "Image.hpp"

using namespace sqlite_orm;

int DbImage::InsertImage(Image &newImage) {
    return DB->insert<Image>(newImage);
}

void DbImage::DeleteImage(Image &image) {
    DB->remove<Image>(image.id);
}

std::vector<Image> DbImage::SelectAllImages() {
    return DB->get_all<Image>();
}

Image DbImage::SelectOneImage(int imageId) {
    return DB->get<Image>(imageId);
}

void DbImage::UpdateImage(Image &image) {
    DB->update(image);
}