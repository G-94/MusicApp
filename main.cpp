#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QStandardPaths>
#include <QDir>

#include "musicapi.h"
#include "playerservice.h"
#include "artistsservice.h"
#include "collectionservice.h"
#include "albumservice.h"
#include "genreservice.h"
#include "localsearchservice.h"
#include "userdatamanager.h"
#include "searchservice.h"

int main(int argc, char *argv[])
{





#if false

    QGuiApplication a(argc, argv);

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
    Service::SearchService* s = new Service::SearchService(&m);

    QObject::connect(file_manager, &User_Data::FileManager::downloadError, [](QString msg) {
        qDebug() << msg;
    });

    QObject::connect(p, &MusicPlayer::PlayerService::tracklistChanged, [p]() {
        p->play();
    });

    QObject::connect(s, &Service::SearchService::songsOnePageFind, [p, manager, file_manager] (std::shared_ptr<QVector<Song::SongItem>> res) {
        for (auto& el : *res) {
            qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
        }
        p->setTracklist(res);
        QString song_title = res->at(0).getTitle() + " (" + res->at(0).getId() + ")" + ".mp3";
        file_manager->download(res->at(0).getSourceUrl(), song_title);
    });

    QObject::connect(s, &Service::SearchService::songsFind, [p, manager, file_manager] (std::shared_ptr<QVector<Song::SongItem>> res) {
        qDebug() << "SECOND REQUEST";

        for (auto& el : *res) {
            qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
        }
    });

    QObject::connect(s, &Service::SearchService::artistsFind, [] (std::shared_ptr<QVector<Artists::ArtistItem>> res) {
        for (auto& el : *res) {
            qDebug() << el.getName() << el.getId() << "\n";
        }
    });

    QObject::connect(s, &Service::SearchService::albumsFind, [] (std::shared_ptr<QVector<Album::AlbumItem>> res) {
        for (auto& el : *res) {
            qDebug() << el.getTitle() << el.getYear() << el.getId() << "\n";
        }
    });

    s->search("Eminem");

    m.getSongsByGenre("51");

    QObject::connect(&m, &Api::MusicApi::songsByGenreLoaded, [p] (std::shared_ptr<QVector<Song::SongItem>> res) {
        for (auto el : *res) {
            qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
        }
        p->setSong(res->at(0));
    });

    m.getSongsCollection("10181");

    QObject::connect(&m, &Api::MusicApi::songsCollectionLoaded, [p] (std::shared_ptr<QVector<Song::SongItem>> res) {
        for (auto el : *res) {
            qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
        }
        p->setSong(res->at(0));
    });

    m.getSongsAlbum("488389");

    QObject::connect(&m, &Api::MusicApi::songsAlbumLoaded, [p] (std::shared_ptr<QVector<Song::SongItem>> res) {
        for (auto el : *res) {
            qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
        }
        p->setSong(res->at(0));
    });

    m.getSongsByArtist("584601");

    QObject::connect(&m, &Api::MusicApi::songsByArtistLoaded, [p] (std::shared_ptr<QVector<Song::SongItem>> res) {
        for (auto el : *res) {
            qDebug() << el.getAuthor() << el.getTitle() << el.getDuration() << el.getId() << el.getSourceUrl() << "\n";
        }
        p->setSong(res->at(0));
    });

    m.getRadios();

    QObject::connect(&m, &Api::MusicApi::radiosListLoaded, [p] (std::shared_ptr<QVector<Radio::RadioItem>> res) {
        for (auto& el : *res) {
            qDebug() << el.getTitle() << el.getId() << el.getSourceImgUrl() << el.getSourceUrl() << "\n";
        }
        p->setRadioStream(res->at(5));
        p->play();
    });

    m.getCollections(2);

    QObject::connect(&m, &Api::MusicApi::collectionsListLoaded, [] (std::shared_ptr<QVector<Collection::CollectionItem>> res) {
        User_Data::UserDataLoader ld;
        ld.SaveMusicItems(Paths::familiarCollectionsPath(), *res);
        for (auto& el : *res) {
            qDebug() << el.getTitle()<< el.getId() << "\n";
        }

        qDebug("fdskfdsfdlsfjdskfn\n\\n\n\n\n\n\\n\n\n\n\n\n");
        QVector<Collection::CollectionItem> te;
        ld.LoadMusicItems(Paths::familiarCollectionsPath(), te);

        for (auto& el : te) {
            qDebug() << el.getTitle()<< el.getId() << "\n";
        }
    });

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("playerService", p);
    engine.rootContext()->setContextProperty("userDataManager", manager);
    engine.rootContext()->setContextProperty("musicApi", &m);
    engine.loadFromModule("MusicApp", "Main");
    if (engine.rootObjects().isEmpty())
        return -1;

    return a.exec();
#endif

}