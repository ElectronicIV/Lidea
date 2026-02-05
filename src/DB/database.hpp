#pragma once

#include <string>

#include "Audio.hpp"
#include "Image.hpp"
#include "Video.hpp"

namespace DB {

class Database {
private:
    Database();
    std::string _path;

public:
    ~Database() = default;

    static Database
    create_db();
    std::string &
    getPath() {
        return _path;
    };

    DbAudio audio;
    DbImage image;
    DbVideo video;
};

} // namespace DB
