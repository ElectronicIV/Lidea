#pragma once

#include <vector>

#include "Schema.hpp"

class DbVideo {
    public:
        DbVideo() = default;
        ~DbVideo() = default;

        int InsertVideo(Video);
        void DeleteVideo(Video);
        std::vector<Video> SelectAllVideos();
        Video SelectOneVideo(int);
        void UpdateVideo(Video &);
};
