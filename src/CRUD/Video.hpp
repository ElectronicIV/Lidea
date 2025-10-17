#include <memory>
#include <vector>

#include "Schema.hpp"

#pragma once

class DbVideo {
    public:
        DbVideo() = default;
        DbVideo(std::shared_ptr<decltype(initStorage(""))>);
        ~DbVideo() = default;

        int InsertVideo(Video);
        void DeleteVideo(Video);
        std::vector<Video> SelectAllVideos();
        Video SelectOneVideo(int);
        void UpdateVideo(Video &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};