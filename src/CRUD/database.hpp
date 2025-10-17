#pragma once

#include <string>

#include "Audio.hpp"
#include "Image.hpp"
#include "User.hpp"
#include "Video.hpp"

class Database {
    public:
        Database(std::string file);
        ~Database() = default;
        DbAudio audio;
        DbImage image;
        DbUser user;
        DbVideo video;

    private:
        std::string file;
};
