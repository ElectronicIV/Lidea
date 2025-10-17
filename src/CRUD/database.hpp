#include <memory>
#include <string>

#include "Audio.hpp"
#include "Image.hpp"
#include "User.hpp"
#include "Video.hpp"

#pragma once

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
        std::shared_ptr<decltype(initStorage(""))> db;
};

std::shared_ptr<decltype(initStorage(""))> createDB(std::string file);
