#pragma once
#include <string>
#include <array>
#include <memory>
#include <stdexcept>
#include <cstdio>
#include <iostream>

class YouTubeDL {
public:
    static std::string get_stream_url(const std::string& video_url,
                                      const std::string& format = "best[ext=mp4][height<=1080][fps<=60][protocol=https]") {
        std::string cmd = "yt-dlp -f '" + format + "' -g \"" + video_url + "\"";
        std::array<char, 4096> buffer{};
        std::string output;

        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);
        if (!pipe) {
            throw std::runtime_error("Failed to run yt-dlp command.");
        }

        while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
            output += buffer.data();
        }

        if (output.empty()) {
            throw std::runtime_error("yt-dlp did not return a valid URL.");
        }

        // Trim newline characters
        output.erase(output.find_last_not_of("\r\n") + 1);

        std::cout << "🎥 [YouTubeDL] Stream URL: " << output << std::endl;
        return output;
    }
};
