#include "Image.hpp"
#include <optional>

using namespace sqlite_orm;

std::optional<int> DbImage::InsertImage(Image &newImage) {
    std::vector<Image> content = DB->get_all<Image>();

    for (size_t i = 0; i < content.size(); i++)
        if (content[i].name == newImage.name)
            return content[i].id;

    return DB->insert<Image>(newImage);
}
