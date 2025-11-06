#pragma once

#include "nlohmann/json_fwd.hpp"
#include <optional>
#include <string>

class Connexion {
    public:
        Connexion(std::string baseURL);
        ~Connexion() = default;

        std::optional<nlohmann::json> searchFilmByName(std::string name);
        std::optional<nlohmann::json> searchMusicByName(std::string name, std::string author);
    private:
       std::string URL;
       std::string bearer;

};
