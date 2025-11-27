#pragma once

#include "Schema.hpp"

class DbImage {
    public:
        DbImage() = default;
        ~DbImage() = default;

        std::optional<int> InsertImage(Image &newImage);
};