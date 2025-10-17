
#include "Media.hpp"
#include <string>
#include <vector>

#pragma once

class DbAudio {
    public:
        DbAudio() = default;
        DbAudio(std::shared_ptr<decltype(initStorage(""))>);
        ~DbAudio() = default;

        void InsertAudio(Audio);
        void DeleteAudio(Audio);
        std::vector<Audio> SelectAllAudios();
        Audio SelectOneAudio(int);
        void UpdateAudio(Audio &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};