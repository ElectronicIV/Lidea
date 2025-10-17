#pragma once

#include <vector>

#include "Schema.hpp"

class DbAudio {
    public:
        DbAudio() = default;
        ~DbAudio() = default;

        int InsertAudio(Audio);
        void DeleteAudio(Audio);
        std::vector<Audio> SelectAllAudios();
        Audio SelectOneAudio(int);
        void UpdateAudio(Audio &);

};