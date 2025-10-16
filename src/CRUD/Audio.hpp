#include "database.hpp"

class DbAudio {
    public:
        DbAudio(std::string file,
            std::shared_ptr<decltype(initStorage(file))>);
        ~DbAudio();

        void InsertAudio(Audio);
        void DeleteAudio(Audio);
        std::vector<Audio> SelectAllAudios();
        Audio SelectOneAudio(int);
        void UpdateAudio(Audio &);
    private:
        std::string filename;
        std::shared_ptr<decltype(initStorage(""))> db;

};