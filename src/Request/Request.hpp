#pragma once

#include "nlohmann/json_fwd.hpp"
#include <string>

class Connexion {
    public:
        Connexion(std::string baseURL);
        ~Connexion() = default;

        nlohmann::json searchFilmByName(std::string name);
        nlohmann::json searchMusicByName(std::string name, std::string author);
    private:
       std::string URL;
       std::string bearer;

};
