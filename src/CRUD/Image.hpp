#pragma once

#include <vector>

#include "Schema.hpp"

class DbImage {
    public:
        DbImage() = default;
        ~DbImage() = default;

        int InsertImage(Image);
        void DeleteImage(Image);
        std::vector<Image> SelectAllImages();
        Image SelectOneImage(int);
        void UpdateImage(Image &);
};