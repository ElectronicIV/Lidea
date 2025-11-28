#pragma once

#include <string>

#include "Audio.hpp"
#include "Image.hpp"
#include "Video.hpp"

class Database {
    public:
        Database(std::string file);
        ~Database();
        DbAudio audio;
        DbImage image;
        DbVideo video;

    private:
        std::string file;
};

Database create_db();
