#pragma once

#include <vector>

#include "Schema.hpp"

class DbImage {
    public:
        DbImage() = default;
        ~DbImage() = default;

        int InsertImage(Image &newImage);
        void DeleteImage(Image &image);
        std::vector<Image> SelectAllImages();
        Image SelectOneImage(int imageId);
        void UpdateImage(Image &image);
};