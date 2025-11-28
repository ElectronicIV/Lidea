#pragma once

#include <string>

#include "DB/Schema.hpp"

class DbAudio {
    public:
        DbAudio() = default;
        ~DbAudio() = default;

        static
        std::optional<Audio> CreateAudio(const std::string &newAudioUri, const std::string &writer);
};