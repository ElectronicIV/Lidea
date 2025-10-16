#include "database.hpp"

class DbVideo {
    public:
        DbVideo(std::string file,
            std::shared_ptr<decltype(initStorage(file))>);
        ~DbVideo();

        void InsertVideo(Video);
        void DeleteVideo(Video);
        std::vector<Video> SelectAllVideos();
        Video SelectOneVideo(int);
        void UpdateVideo(Video &);
    private:
        std::string filename;
        std::shared_ptr<decltype(initStorage(""))> db;

};