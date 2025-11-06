#include "Image.hpp"
#include <optional>

using namespace sqlite_orm;

std::optional<int> DbImage::InsertImage(Image &newImage) {
    std::vector<Image> content = SelectAllImages();

    for (size_t i = 0; i < content.size(); i++)
        if (content[i].name == newImage.name)
            return content[i].id;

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