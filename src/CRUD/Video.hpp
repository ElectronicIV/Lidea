#pragma once

#include <string>
#include <vector>

#include "../Request/Request.hpp"
#include "Schema.hpp"

class DbVideo {
    public:
        DbVideo();
        ~DbVideo() = default;

        int InsertVideoFromName(std::string newVideo);
        void DeleteVideo(Video &video);
        std::vector<Video> SelectAllVideos();
        Video SelectOneVideo(int videoId);
        void UpdateVideo(Video &video);

    private:
        Connexion connex;
};
