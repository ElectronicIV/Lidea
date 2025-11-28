#pragma once

#include <filesystem>

#include "Audio.hpp"
#include "Image.hpp"
#include "Video.hpp"

class Database {
    public:
        Database(const std::filesystem::path &filename);
        ~Database() = default;
        DbAudio audio;
        DbImage image;
        DbVideo video;
};

Database create_db();
