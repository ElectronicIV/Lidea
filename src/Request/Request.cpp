#include <iostream>
#include <cpr/api.h>
#include <cpr/cprtypes.h>
#include <cpr/curl_container.h>
#include <nlohmann/detail/conversions/from_json.hpp>

#include <nlohmann/json.hpp>
#include <string>

#include "Request.hpp"
#include "nlohmann/json_fwd.hpp"

Connexion::Connexion() {
    URL = "https://api.themoviedb.org/3";
    bearer = std::getenv("BEARER");
}

nlohmann::json Connexion::searchFilmByName(std::string name) {
    auto response = cpr::Get(
        cpr::Url{URL + "/search/movie?query=" + name},
        cpr::Header{
            {"Authorization", "Bearer " + bearer},
            {"Accept", "application/json"}
        }
    );
    if (response.error) {
        std::cerr << "Request error: " << response.error.message << std::endl;
        return nlohmann::json();
    }
    if (response.status_code != 200) {
        std::cerr << "HTTP error: " << response.status_code << std::endl;
        std::cerr << "Response text: " << response.text << std::endl;
        return nlohmann::json();
    }
    return nlohmann::json::parse(response.text);
}
