#pragma once

#include <string>

#include "DB/Schema.hpp"

class DbVideo {
    public:
        DbVideo() = default;
        ~DbVideo() = default;

        static std::optional<Video> InsertVideoFromName(std::string &newVideoURI);
};
