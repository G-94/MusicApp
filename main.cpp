#include <QApplication>

#include "musicapi.h"
#include "playerservice.h"
#include "userdatamanager.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    /*
     *
     *  TODO: DONT FPRGET TO DO MAKE NORMAL SAVE PATH ON LOADING APP
     *
    */

    QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

    QDir().mkpath(dataPath);

    Api::MusicApi m;
    User_Data::UserDataManager* manager = new User_Data::UserDataManager();
    User_Data::FileManager* file_manager = new User_Data::FileManager(dataPath);
    MusicPlayer::Player * player = new MusicPlayer::Player();
    MusicPlayer::PlayerService* p = new MusicPlayer::PlayerService(player, manager, file_manager);

    QObject::connect(file_manager, &User_Data::FileManager::downloadError, [](QString msg) {
        qDebug() << msg;
    });

    QObject::connect(p, &MusicPlayer::PlayerService::tracklistChanged, [p]() {
        p->play();
    });

    m.getSongsArtistsAlbumsByQuery("snoop", true);

    QObject::connect(&m, &Api::MusicApi::songsByQueryLoaded, [p, manager, file_manager] (std::shared_ptr<QVector<Song::SongItem>> res) {
        for (auto& el : *res) {
            qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
        }
        p->setTracklist(res);
        QString song_title = res->at(0).getTitle() + " (" + res->at(0).getId() + ")" + ".mp3";
        file_manager->download(res->at(0).getSourceUrl(), song_title);
    });

    QObject::connect(&m, &Api::MusicApi::artistsListLoaded, [] (std::shared_ptr<QVector<Artists::ArtistItem>> res) {
        for (auto& el : *res) {
            qDebug() << el.getName() << el.getId() << "\n";
        }
    });

    QObject::connect(&m, &Api::MusicApi::albumsListLoaded, [] (std::shared_ptr<QVector<Album::AlbumItem>> res) {
        for (auto& el : *res) {
            qDebug() << el.getTitle() << el.getYear() << el.getId() << "\n";
        }
    });

    // m.getSongsByGenre("51");

    // QObject::connect(&m, &Api::MusicApi::songsByGenreLoaded, [p] (std::shared_ptr<QVector<Song::SongItem>> res) {
    //     for (auto el : *res) {
    //         qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
    //     }
    //     p->setSong(res->at(0));
    // });

    // m.getSongsCollection("10181");

    // QObject::connect(&m, &Api::MusicApi::songsCollectionLoaded, [p] (std::shared_ptr<QVector<Song::SongItem>> res) {
    //     for (auto el : *res) {
    //         qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
    //     }
    //     p->setSong(res->at(0));
    // });

    // m.getSongsAlbum("488389");

    // QObject::connect(&m, &Api::MusicApi::songsAlbumLoaded, [p] (std::shared_ptr<QVector<Song::SongItem>> res) {
    //     for (auto el : *res) {
    //         qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
    //     }
    //     p->setSong(res->at(0));
    // });

    // m.getSongsByArtist("584601");

    // QObject::connect(&m, &Api::MusicApi::songsByArtistLoaded, [p] (std::shared_ptr<QVector<Song::SongItem>> res) {
    //     for (auto el : *res) {
    //         qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
    //     }
    //     p->setSong(res->at(0));
    // });

    // m.getRadios();

    // QObject::connect(&m, &Api::MusicApi::radiosListLoaded, [p] (std::shared_ptr<QVector<Radio::RadioItem>> res) {
    //     for (auto& el : *res) {
    //         qDebug() << el.getTitle() << el.getId() << el.getSourceImgUrl() << el.getSourceUrl() << "\n";
    //     }
    //     p->setRadioStream(res->at(5));
    //     p->play();
    // });

    // m.getCollections(2);

    // QObject::connect(&m, &Api::MusicApi::collectionsListLoaded, [] (std::shared_ptr<QVector<Collection::CollectionItem>> res) {
    //     User_Data::UserDataLoader ld;
    //     ld.SaveMusicItems(Paths::familiarCollectionsPath(), *res);
    //     for (auto& el : *res) {
    //         qDebug() << el.getTitle()<< el.getId() << "\n";
    //     }

    //     qDebug("fdskfdsfdlsfjdskfn\n\\n\n\n\n\n\\n\n\n\n\n\n");
    //     QVector<Collection::CollectionItem> te;
    //     ld.LoadMusicItems(Paths::familiarCollectionsPath(), te);

    //     for (auto& el : te) {
    //         qDebug() << el.getTitle()<< el.getId() << "\n";
    //     }
    // });

    return QApplication::exec();
}
