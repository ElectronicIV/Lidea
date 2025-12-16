#include "Image.hpp"
#include "DB/Schema.hpp"
#include <optional>

using namespace sqlite_orm;

/**
 * @brief create a new imageobject
 *
 * @param imgURI uri of the image
 * @return std::optional<Image> new image
 */
std::optional<Image> DbImage::CreateImage(const std::string& imgURI) {
   size_t pos = imgURI.find_last_of('/');
    size_t ext = imgURI.find(".png");
    std::string newImg;
    if (pos == ext)
        newImg = imgURI;
    else
        newImg = imgURI.substr(pos, ext);
    Image newImage = {
        1,
        newImg,
        "",
        imgURI,
        true,
        0,
        true,
        "",
        0
    };

    int count = DB->count<Audio>(where(c(&Image::name) == newImage.name));
    if (count == 0)
        return newImage;
    return std::nullopt;
}
