#include <cpr/cpr.h>
#include <memory>

#include "Logger.hpp"

#include "Request.hpp"

/**
 * @brief create an api Client
 *
 * @return std::shared_ptr<APIClient> new client API
 */
std::shared_ptr<APIClient>
APIClient::create() {
    APIClient out;
    std::ifstream file("/etc/lidea/lidea.json");
    if (!file.is_open()) {
        LOG_ERROR("No configuration file: {}, {}", errno, strerror(errno));
        return nullptr;
    }
    nlohmann::json json = nlohmann::json::parse(file, nullptr, false);
    if (json.is_discarded()) {
        LOG_ERROR("Failed to parse configuration file.");
        return nullptr;
    }
    try {
        out.bearer = json["BEARER"];
    } catch (const std::exception &e) {
        LOG_ERROR(
            "Failed to get BEARER token from configuration "
            "file: {}",
            e.what()
        );
        return nullptr;
    }
    return std::make_shared<APIClient>(out);
}

/**
 * @brief get the the info from a film based on a its name
 *
 * @param name name of the film
 * @return std::optional<nlohmann::json> info on the film
 * (in json)
 */
std::optional<nlohmann::json>
APIClient::searchFilmByName(const std::string &name) {
    const cpr::Url url(url_video + "/search/movie?query=" + name);
    const cpr::Header header(
        { { "Authorization", "Bearer " + bearer }, { "Accept", "application/json" } }
    );
    cpr::Response response = cpr::Get(url, header);

    if (response.error) {
        LOG_ERROR("Request error: {}", response.error.message);
        return std::nullopt;
    }
    if (response.status_code != 200) {
        LOG_ERROR("HTTP error: {}", response.status_code);
        LOG_ERROR("Response text: {}", response.text);
        return std::nullopt;
    }
    nlohmann::json out = nlohmann::json::parse(response.text, nullptr, false);
    if (out.is_discarded()) {
        LOG_ERROR("Failed to parse JSON response.");
        return std::nullopt;
    }
    return out;
}

/**
 * @brief get the information of a music
 *
 * @param name name of the music
 * @param author author of the music
 * @return std::optional<nlohmann::json> info on the music
 * (in json)
 */
std::optional<nlohmann::json>
APIClient::searchMusicByName(const std::string &name, const std::string &author) {
    cpr::util::SecureString newName   = cpr::util::urlEncode(name);
    cpr::util::SecureString newAuthor = cpr::util::urlEncode(author);
    const cpr::Url url(std::format("{}/search.php?s={}&t={}", url_audio, newAuthor, newName));
    cpr::Response response = cpr::Get(url);

    if (response.error.code != cpr::ErrorCode::OK) {
        LOG_ERROR("Request error: {}", response.error.message);
        return std::nullopt;
    }
    if (response.status_code != 200) {
        LOG_ERROR("HTTP error: {}", response.status_code);
        return std::nullopt;
    }
    if (response.text.empty()) {
        LOG_ERROR("Empty response body.");
        return std::nullopt;
    }

    nlohmann::json json = nlohmann::json::parse(response.text, nullptr, false);
    if (json.is_discarded()) {
        LOG_ERROR("Failed to parse JSON response.");
        return std::nullopt;
    }
    nlohmann::json artist;
    try {
        artist = json["artists"][0];
    } catch (const std::exception &e) {
        LOG_ERROR("JSON parse or validation error: {}", e.what());
        return std::nullopt;
    }
    if (!artist.contains("strArtist") || artist["strArtist"].empty()) {
        LOG_ERROR("No track found.");
        return std::nullopt;
    }
    return artist;
}

/**
 * @brief get the yt-dlp link to a video based on its url
 *
 * @param url url to the video
 * @return std::optional<std::string> yt-dlp link of the
 * video
 */
std::optional<std::string>
APIClient::getYtUrl(const std::string &url) {
    const std::string_view opts = "best[ext=mp4][height<=1080][fps<=60][protocol="
                                  "https]";
    std::string cmd             = std::format("yt-dlp -f '{}' -g '{}'", opts, url);
    std::array<char, 4096> buffer{};
    std::string output;

    std::unique_ptr<FILE, int (*)(FILE *)> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe)
        return std::nullopt;

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
        output += buffer.data();

    if (output.empty())
        return std::nullopt;

    // Trim newline characters
    output.erase(output.find_last_not_of("\r\n") + 1);
    return output;
}
