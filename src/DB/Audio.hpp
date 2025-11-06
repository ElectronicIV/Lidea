#pragma once

#include <string>
#include <vector>

#include "Schema.hpp"
#include "Request/Request.hpp"

class DbAudio {
    public:
        DbAudio();
        ~DbAudio() = default;

        std::optional<int> InsertAudio(std::string newAudio);
        void DeleteAudio(Audio &audio);
        std::vector<Audio> SelectAllAudios();
        Audio SelectOneAudio(int audioId);
        void UpdateAudio(Audio &audio);

    private:
        Connexion TADB_conn;
};