#pragma once

#include <string>

#include "Request/Request.hpp"

class DbAudio {
    private:
        Connexion TADB_conn;

    public:
        DbAudio();
        ~DbAudio() = default;

        std::optional<int> InsertAudio(std::string newAudio);
};