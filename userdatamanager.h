/*

-------------------------------------------------------------------------

    UserDataManager class is used to manage user states like
        current state of liked (and other user data lists)
            tracklists what used in other parts in app

    All loaders and savers works async

-------------------------------------------------------------------------

*/

#ifndef USERDATAMANAGER_H
#define USERDATAMANAGER_H

#include <QString>
#include <QObject>
#include <QVector>
#include <QFutureWatcher>
#include <QtConcurrent/QtConcurrentRun>

#include "musicapi.h"
#include "songitem.h"
#include "radioitem.h"
#include "artistitem.h"
#include "collectionitem.h"
#include "albumitem.h"
#include "genreitem.h"
#include "userdataloader.h"
#include "paths.h"

namespace User_Data {

class UserDataManager final : public QObject
{

    Q_OBJECT
public:
    UserDataManager(QObject *parent = nullptr);

    //async func that loads all user data
    void preloadUserData(std::shared_ptr<Api::MusicApi> music_api);

public:

    // savers async
    void saveFamiliarRadios();
    void saveLikedDownloadedSongs();
    void saveFamiliarSongs();
    void saveFamiliarArtists();
    void saveFamiliarAlbums();
    void saveFamiliarCollections();
    void saveGenresList();

private:

    // loaders async
    void loadFamiliarRadios();
    void loadLikedDownloadedSongs();
    void loadFamiliarSongs();
    void loadFamiliarArtists();
    void loadFamiliarAlbums();
    void loadFamiliarCollections();
    void loadGenresList();

public:

    // async load radios
    void loadRadiosOnline(std::shared_ptr<Api::MusicApi> api);

public:

    //getters
    const QVector<Song::SongItem>& getFamiliarTracklist() const noexcept;
    const QVector<Song::SongItem>& getLikedTracklist() const noexcept;
    const QVector<Song::SongItem>& getDownloadedTracklist() const noexcept;

    const QVector<Artists::ArtistItem>& getFamiliarArtists() const noexcept;
    const QVector<Album::AlbumItem>& getFamiliarAlbums() const noexcept;
    const QVector<Collection::CollectionItem>& getFamiliarCollections() const noexcept;

    const QVector<Radio::RadioItem>& getFamiliarRadios() const noexcept;
    const QVector<Radio::RadioItem>& getRadioStationsList() const noexcept;

    const QVector<Song::SongItem>& getHistoryTracklist() const noexcept;

    const QVector<Genre::GenreItem>& getGenresList() const noexcept;

public:

    // played counters increments
    void incrementFamiliarSongCounter(const QString& id);
    void incrementLikedSongCounter(const QString& id);
    void incrementDownloadedSongCounter(const QString& id);
    void incrementFamiliarArtistCounter(const QString& id);
    void incrementFamiliarAlbumCounter(const QString& id);
    void incrementFamiliarCollectionCounter(const QString& id);
    void incrementFamiliarRadioCounter(const QString& id);
    void incrementGenreCounter(const QString& id);

private:

    User_Data::UserDataLoader loader_;

    // player's states
    QVector<Song::SongItem> familiar_tracklist_;
    QVector<Song::SongItem> liked_tracklist_;
    QVector<Song::SongItem> downloaded_tracklist_;

    QVector<Artists::ArtistItem> familiar_artists_;
    QVector<Album::AlbumItem> familiar_albums_;
    QVector<Collection::CollectionItem> familiar_collections_;

    QVector<Radio::RadioItem> familiar_radios_;
    QVector<Radio::RadioItem> radio_stations_list_;

    QVector<Song::SongItem> history_tracklist_;

    QVector<Genre::GenreItem> genres_list_;

private:

    // familair songs stores up to 5000
    void shrinkFamiliarToMaxSize();

private:

    template <typename Container>
    bool checkInCollection(const Container& container, const typename Container::value_type& item) {
        const QString& id = item.getId();
        return std::find_if(container.begin(), container.end(), [&id](const auto& it) {
                return it.getId() == id;
            }
        ) != container.end();
    }

    template <typename Container>
    typename Container::value_type* getItemById(Container& container, const QString& id) {
        auto it = std::find_if(container.begin(), container.end(), [&id](const auto& it) {
                   return it.getId() == id;
        });

        if (it != container.end()) return &(*it);
        return nullptr;
    }

    template <typename Container>
    bool removeItem(Container& container, const typename Container::value_type& item) {
        const QString& id = item.getId();
        auto it = std::find_if(container.begin(), container.end(),
                [id] (const auto& s) {
                    return s.getId() == id;
        });

        if (it == container.end()) {
            return false;
        }

        container.remove(static_cast<qsizetype>(it - container.begin()));
        return true;
    }

public:

    // adders
    void addLikedSong(const Song::SongItem& song);
    void addDownloadedSong(const Song::SongItem& song);
    void addFamiliarSong(const Song::SongItem& song);
    void addFamiliarArtist(const Artists::ArtistItem& artist);
    void addFamiliarAlbum(const Album::AlbumItem& album);
    void addFamiliarCollection(const Collection::CollectionItem& collection);
    void addFamiliarRadio(const Radio::RadioItem& radio);
    void addSongToHistory(const Song::SongItem& song);

    // removers
    bool removeSongFromLiked(const Song::SongItem& song);
    bool removeSongFromDownloaded(const Song::SongItem& song);

    // sync all songs vectors
    void syncLike(const QString& id, bool state);
    void syncDownload(const QString& id, bool state);

signals:

    void familiarRadiosLoaded();
    void familiarRadiosSaved();

    void likedDownloadedSongsLoaded();
    void likedDownloadedSongsSaved();

    void familiarSongsLoaded();
    void familiarSongsSaved();

    void familiarArtistsLoaded();
    void familiarArtistsSaved();

    void familiarAlbumsLoaded();
    void familiarAlbumsSaved();

    void familiarCollectionsLoaded();
    void familiarCollectionsSaved();

    void radiosOnlineLoaded();

    void genresLoaded();
    void genresSaved();

    void error(QString msg);
};

}

#endif // USERDATAMANAGER_H