#include <memory>
#include <string>
#include <vector>

#include "Schema.hpp"

#pragma once

class DbAudio {
    public:
        DbAudio() = default;
        DbAudio(std::shared_ptr<decltype(initStorage(""))>);
        ~DbAudio() = default;

        int InsertAudio(Audio);
        void DeleteAudio(Audio);
        std::vector<Audio> SelectAllAudios();
        Audio SelectOneAudio(int);
        void UpdateAudio(Audio &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};