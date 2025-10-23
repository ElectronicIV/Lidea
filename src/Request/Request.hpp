
#include "nlohmann/json_fwd.hpp"
#include <string>

class Connexion {
    public:
        Connexion();
        ~Connexion() = default;

        nlohmann::json searchFilmByName(std::string name);
    private:
       std::string URL;
       std::string bearer;

};
