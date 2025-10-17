#include <memory>
#include <vector>

#include "Media.hpp"

#pragma once

class DbVideo {
    public:
        DbVideo() = default;
        DbVideo(std::shared_ptr<decltype(initStorage(""))>);
        ~DbVideo() = default;

        void InsertVideo(Video);
        void DeleteVideo(Video);
        std::vector<Video> SelectAllVideos();
        Video SelectOneVideo(int);
        void UpdateVideo(Video &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};