#pragma once

#include <vector>

#include "Schema.hpp"

class DbAudio {
    public:
        DbAudio() = default;
        ~DbAudio() = default;

        int InsertAudio(Audio &newAudio);
        void DeleteAudio(Audio &audio);
        std::vector<Audio> SelectAllAudios();
        Audio SelectOneAudio(int audioId);
        void UpdateAudio(Audio &audio);

};