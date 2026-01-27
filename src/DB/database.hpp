#pragma once

#include <filesystem>

#include "Audio.hpp"
#include "Image.hpp"
#include "Video.hpp"

namespace DB {

class Database {
private:
    Database(const std::filesystem::path &filename);

public:
    ~Database() = default;

    static Database
    create_db();

    DbAudio audio;
    DbImage image;
    DbVideo video;
};

} // namespace DB
