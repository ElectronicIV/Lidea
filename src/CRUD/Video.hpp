#pragma once

#include <vector>

#include "Schema.hpp"

class DbVideo {
    public:
        DbVideo() = default;
        ~DbVideo() = default;

        int InsertVideo(Video &newVideo);
        void DeleteVideo(Video &video);
        std::vector<Video> SelectAllVideos();
        Video SelectOneVideo(int videoId);
        void UpdateVideo(Video &video);
};
