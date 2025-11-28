#pragma once

#include "Schema.hpp"

class DbImage {
    public:
        DbImage() = default;
        ~DbImage() = default;

        static std::optional<Image> CreateImage(const std::string& imgURI);
};