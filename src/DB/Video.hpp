#pragma once

#include <string>

#include "Request/Request.hpp"

class DbVideo {
    private:
        Connexion TMDB_conn;


    public:
        DbVideo();
        ~DbVideo() = default;

        std::optional<int> InsertVideoFromName(std::string newVideo);
};
