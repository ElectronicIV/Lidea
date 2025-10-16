#include <memory>
#include <vector>

#include "Media.hpp"

class DbVideo {
    public:
        DbVideo();
        DbVideo(std::shared_ptr<decltype(initStorage(""))>);
        ~DbVideo();

        void InsertVideo(Video);
        void DeleteVideo(Video);
        std::vector<Video> SelectAllVideos();
        Video SelectOneVideo(int);
        void UpdateVideo(Video &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};