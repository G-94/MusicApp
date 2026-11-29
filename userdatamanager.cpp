#include "userdatamanager.h"

User_Data::UserDataManager::UserDataManager(QObject *parent) : QObject(parent)
{}

void User_Data::UserDataManager::preloadUserData(std::shared_ptr<Api::MusicApi> music_api)
{
    loadLikedDownloadedSongs();
    loadFamiliarSongs();
    loadFamiliarAlbums();
    loadFamiliarArtists();
    loadFamiliarCollections();
    loadFamiliarRadios();
    loadRadiosOnline(music_api);
    loadGenresList();
}

// -------------------------
//
//         savers
//
// -------------------------

void User_Data::UserDataManager::saveFamiliarRadios()
{
    QString path = Paths::familiarRadiosPath();
    const QVector<Radio::RadioItem> familiar_radios_copy = this->familiar_radios_;

    auto future = QtConcurrent::run([this, path, familiar_radios_copy]() -> bool {
        return loader_.saveMusicItems(path, familiar_radios_copy);
    });

    auto* watcher = new QFutureWatcher<bool>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        bool result = watcher->result();

        if (result) {
            emit familiarRadiosSaved();
        } else {
            emit error("Error while saving familiarRadios");
        }
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::saveLikedDownloadedSongs()
{
    QString path = Paths::likedAndDownloadsSongsPath();

    const QVector<Song::SongItem> liked_copy = liked_tracklist_;
    const QVector<Song::SongItem> downloaded_copy = downloaded_tracklist_;

    auto future = QtConcurrent::run([this, path, liked_copy, downloaded_copy]() -> bool {
        QSet<QString> unique_songs_ids;
        QVector<Song::SongItem> merged;
        merged.reserve(liked_copy.size() + downloaded_copy.size());

        // add only unique songs

        for (const Song::SongItem& song : liked_copy) {
            if (not unique_songs_ids.contains(song.getId())) {
                unique_songs_ids.insert(song.getId());
                merged.append(song);
            }
        }

        for (const Song::SongItem& song : downloaded_copy) {
            if (not unique_songs_ids.contains(song.getId())) {
                unique_songs_ids.insert(song.getId());
                merged.append(song);
            }
        }

        return loader_.saveMusicItems(path, merged);
    });

    auto* watcher = new QFutureWatcher<bool>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        bool result = watcher->result();

        if (result) {
            emit likedDownloadedSongsSaved();
        } else {
            emit error("Error while saving likedDownloadedSongs");
        }
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::saveFamiliarSongs()
{
    QString path = Paths::familiarSongsPath();
    const QVector<Song::SongItem> familiar_tracklist_copy = this->familiar_tracklist_;

    auto future = QtConcurrent::run([this, path, familiar_tracklist_copy]() -> bool {
        return loader_.saveMusicItems(path, familiar_tracklist_copy);
    });

    auto* watcher = new QFutureWatcher<bool>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        bool result = watcher->result();

        if (result) {
            emit familiarSongsSaved();
        } else {
            emit error("Error while saving familiarSongs");
        }
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::saveFamiliarArtists()
{
    QString path = Paths::familiarArtistsPath();
    const QVector<Artists::ArtistItem> familiar_artists_copy = this->familiar_artists_;

    auto future = QtConcurrent::run([this, path, familiar_artists_copy]() -> bool {
        return loader_.saveMusicItems(path, familiar_artists_copy);
    });

    auto* watcher = new QFutureWatcher<bool>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        bool result = watcher->result();

        if (result) {
            emit familiarArtistsSaved();
        } else {
            emit error("Error while saving familiarArtists");
        }
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::saveFamiliarAlbums()
{
    QString path = Paths::familiarAlbumsPath();
    const QVector<Album::AlbumItem> familiar_albums_copy = this->familiar_albums_;

    auto future = QtConcurrent::run([this, path, familiar_albums_copy]() -> bool {
        return loader_.saveMusicItems(path, familiar_albums_copy);
    });

    auto* watcher = new QFutureWatcher<bool>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        bool result = watcher->result();

        if (result) {
            emit familiarAlbumsSaved();
        } else {
            emit error("Error while saving familiarAlbums");
        }
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::saveFamiliarCollections()
{
    QString path = Paths::familiarCollectionsPath();
    const QVector<Collection::CollectionItem> familiar_collections_copy = this->familiar_collections_;

    auto future = QtConcurrent::run([this, path, familiar_collections_copy]() -> bool {
        return loader_.saveMusicItems(path, familiar_collections_copy);
    });

    auto* watcher = new QFutureWatcher<bool>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        bool result = watcher->result();

        if (result) {
            emit familiarCollectionsSaved();
        } else {
            emit error("Error while saving familiarCollections");
        }
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::saveGenresList()
{
    QString path = Paths::genresPath();
    const QVector<Genre::GenreItem> genres_copy = this->genres_list_;

    auto future = QtConcurrent::run([this, path, genres_copy]() -> bool {
        return loader_.saveMusicItems(path, genres_copy);
    });

    auto* watcher = new QFutureWatcher<bool>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        bool result = watcher->result();

        if (result) {
            emit genresSaved();
        } else {
            emit error("Error while saving genres");
        }
    });

    watcher->setFuture(future);
}

// -------------------------
//
//         loaders
//
// -------------------------

void User_Data::UserDataManager::loadFamiliarRadios()
{
    QString path = Paths::familiarRadiosPath();
    auto future = QtConcurrent::run([this, path]() -> QVector<Radio::RadioItem> {
        return loader_.loadMusicItems<Radio::RadioItem>(path);
    });

    auto* watcher = new QFutureWatcher<QVector<Radio::RadioItem>>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        this->familiar_radios_ = watcher->result();

        emit familiarRadiosLoaded();
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::loadLikedDownloadedSongs()
{
    QString path = Paths::likedAndDownloadsSongsPath();
    auto future = QtConcurrent::run([this, path]() -> QVector<Song::SongItem> {
        return loader_.loadMusicItems<Song::SongItem>(path);
    });

    auto* watcher = new QFutureWatcher<QVector<Song::SongItem>>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher] () {
        watcher->deleteLater();
        QVector<Song::SongItem> data = watcher->result();

        // clear to add new data
        this->liked_tracklist_.clear();
        this->downloaded_tracklist_.clear();

        this->liked_tracklist_.reserve(data.size());
        this->downloaded_tracklist_.reserve(data.size());

        // check songs and adding them in tracklists
        for (Song::SongItem& song : data) {
            const bool liked = song.isLiked();
            const bool downloaded = song.isDownloaded();

            if (liked and downloaded) {
                this->liked_tracklist_.append(song);
                this->downloaded_tracklist_.append(std::move(song));
            } else if (liked) {
                this->liked_tracklist_.append(std::move(song));
            } else if (downloaded) {
                this->downloaded_tracklist_.append(std::move(song));
            }
        }

        emit likedDownloadedSongsLoaded();
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::loadFamiliarSongs()
{
    QString path = Paths::familiarSongsPath();
    auto future = QtConcurrent::run([this, path]() -> QVector<Song::SongItem> {
        return loader_.loadMusicItems<Song::SongItem>(path);
    });

    auto* watcher = new QFutureWatcher<QVector<Song::SongItem>>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        this->familiar_tracklist_ = watcher->result();

        emit familiarSongsLoaded();
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::loadFamiliarArtists()
{
    QString path = Paths::familiarArtistsPath();
    auto future = QtConcurrent::run([this, path]() -> QVector<Artists::ArtistItem> {
        return loader_.loadMusicItems<Artists::ArtistItem>(path);
    });

    auto* watcher = new QFutureWatcher<QVector<Artists::ArtistItem>>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        this->familiar_artists_ = watcher->result();

        emit familiarArtistsLoaded();
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::loadFamiliarAlbums()
{
    QString path = Paths::familiarAlbumsPath();
    auto future = QtConcurrent::run([this, path]() -> QVector<Album::AlbumItem> {
        return loader_.loadMusicItems<Album::AlbumItem>(path);
    });

    auto* watcher = new QFutureWatcher<QVector<Album::AlbumItem>>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        this->familiar_albums_ = watcher->result();

        emit familiarAlbumsLoaded();
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::loadFamiliarCollections()
{
    QString path = Paths::familiarCollectionsPath();
    auto future = QtConcurrent::run([this, path]() -> QVector<Collection::CollectionItem> {
        return loader_.loadMusicItems<Collection::CollectionItem>(path);
    });

    auto* watcher = new QFutureWatcher<QVector<Collection::CollectionItem>>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        this->familiar_collections_ = watcher->result();

        emit familiarCollectionsLoaded();
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::loadGenresList()
{
    QString path = Paths::genresPath();
    auto future = QtConcurrent::run([this, path]() -> QVector<Genre::GenreItem> {
        return loader_.loadMusicItems<Genre::GenreItem>(path);
    });

    auto* watcher = new QFutureWatcher<QVector<Genre::GenreItem>>(this);
    QObject::connect(watcher, &QFutureWatcherBase::finished, this, [this, watcher]() {
        watcher->deleteLater();
        this->genres_list_ = watcher->result();

        emit genresLoaded();
    });

    watcher->setFuture(future);
}

void User_Data::UserDataManager::loadRadiosOnline(std::shared_ptr<Api::MusicApi> api)
{
    QObject::connect(api.get(), &Api::MusicApi::radiosListLoaded, this,
        [this](std::shared_ptr<QVector<Radio::RadioItem>> result) {
            if (result)
                this->radio_stations_list_ = std::move(*result);
            emit radiosOnlineLoaded();
    });

    api->getRadios();
}

// -------------------------
//
//         getters
//
// -------------------------

const QVector<Song::SongItem> &User_Data::UserDataManager::getFamiliarTracklist() const noexcept
{
    return this->familiar_tracklist_;
}

const QVector<Song::SongItem> &User_Data::UserDataManager::getLikedTracklist() const noexcept
{
    return this->liked_tracklist_;
}

const QVector<Song::SongItem> &User_Data::UserDataManager::getDownloadedTracklist() const noexcept
{
    return this->downloaded_tracklist_;
}

const QVector<Artists::ArtistItem> &User_Data::UserDataManager::getFamiliarArtists() const noexcept
{
    return this->familiar_artists_;
}

const QVector<Album::AlbumItem> &User_Data::UserDataManager::getFamiliarAlbums() const noexcept
{
    return this->familiar_albums_;
}

const QVector<Collection::CollectionItem> &User_Data::UserDataManager::getFamiliarCollections() const noexcept
{
    return this->familiar_collections_;
}

const QVector<Radio::RadioItem> &User_Data::UserDataManager::getFamiliarRadios() const noexcept
{
    return this->familiar_radios_;
}

const QVector<Radio::RadioItem> &User_Data::UserDataManager::getRadioStationsList() const noexcept
{
    return this->radio_stations_list_;
}

const QVector<Song::SongItem> &User_Data::UserDataManager::getHistoryTracklist() const noexcept
{
    return this->history_tracklist_;
}

const QVector<Genre::GenreItem> &User_Data::UserDataManager::getGenresList() const noexcept
{
    return this->genres_list_;
}

// -------------------------
//
// played counter increments
//
// -------------------------

void User_Data::UserDataManager::incrementFamiliarSongCounter(const QString &id)
{
    auto it = getItemById(this->familiar_tracklist_, id);
    if (it) {
        it->incrPlayedCounter();
    }
}

void User_Data::UserDataManager::incrementLikedSongCounter(const QString &id)
{
    auto it = getItemById(this->liked_tracklist_, id);
    if (it) {
        it->incrPlayedCounter();
    }
}

void User_Data::UserDataManager::incrementDownloadedSongCounter(const QString &id)
{
    auto it = getItemById(this->downloaded_tracklist_, id);
    if (it) {
        it->incrPlayedCounter();
    }
}

void User_Data::UserDataManager::incrementFamiliarArtistCounter(const QString &id)
{
    auto it = getItemById(this->familiar_artists_, id);
    if (it) {
        it->incrPlayedCounter();
    }
}

void User_Data::UserDataManager::incrementFamiliarAlbumCounter(const QString &id)
{
    auto it = getItemById(this->familiar_albums_, id);
    if (it) {
        it->incrPlayedCounter();
    }
}

void User_Data::UserDataManager::incrementFamiliarCollectionCounter(const QString &id)
{
    auto it = getItemById(this->familiar_collections_, id);
    if (it) {
        it->incrPlayedCounter();
    }
}

void User_Data::UserDataManager::incrementFamiliarRadioCounter(const QString &id)
{
    auto it = getItemById(this->familiar_radios_, id);
    if (it) {
        it->incrPlayedCounter();
    }
}

void User_Data::UserDataManager::incrementGenreCounter(const QString &id)
{
    auto it = getItemById(this->genres_list_, id);
    if (it) {
        it->incrPlayedCounter();
    }
}

void User_Data::UserDataManager::shrinkFamiliarToMaxSize()
{
    if (this->familiar_tracklist_.size() > User_Data::MAX_FAMILIAR_TRACKLIST_SIZE) {
        this->familiar_tracklist_.remove(0, User_Data::FAMILIAR_TRACKLIST_TRIM_COUNT);
    }
}

// -------------------------
//
//         adders
//
// -------------------------

void User_Data::UserDataManager::addLikedSong(const Song::SongItem &song)
{
    if (checkInCollection(this->liked_tracklist_, song)) return;
    this->liked_tracklist_.append(song);
}

void User_Data::UserDataManager::addDownloadedSong(const Song::SongItem &song)
{
    if (checkInCollection(this->downloaded_tracklist_, song)) return;
    this->downloaded_tracklist_.append(song);
}

void User_Data::UserDataManager::addFamiliarSong(const Song::SongItem &song)
{
    if (checkInCollection(this->familiar_tracklist_, song)) return;
    this->familiar_tracklist_.append(song);
    shrinkFamiliarToMaxSize();
}

void User_Data::UserDataManager::addFamiliarArtist(const Artists::ArtistItem &artist)
{
    if (checkInCollection(this->familiar_artists_, artist)) return;
    this->familiar_artists_.append(artist);
}

void User_Data::UserDataManager::addFamiliarAlbum(const Album::AlbumItem &album)
{
    if (checkInCollection(this->familiar_albums_, album)) return;
    this->familiar_albums_.append(album);
}

void User_Data::UserDataManager::addFamiliarCollection(const Collection::CollectionItem &collection)
{
    if (checkInCollection(this->familiar_collections_, collection)) return;
    this->familiar_collections_.append(collection);
}

void User_Data::UserDataManager::addFamiliarRadio(const Radio::RadioItem &radio)
{
    if (checkInCollection(this->familiar_radios_, radio)) return;
    this->familiar_radios_.append(radio);
}

void User_Data::UserDataManager::addSongToHistory(const Song::SongItem &song)
{
    if (checkInCollection(this->history_tracklist_, song)) return;
    this->history_tracklist_.append(song);
}

// -------------------------
//
//         removers
//
// -------------------------

bool User_Data::UserDataManager::removeSongFromLiked(const Song::SongItem &song)
{
    return removeItem(this->liked_tracklist_, song);
}

bool User_Data::UserDataManager::removeSongFromDownloaded(const Song::SongItem &song)
{
    return removeItem(this->downloaded_tracklist_, song);
}

// -------------------------
//
//    sync songs states
//
// -------------------------

void User_Data::UserDataManager::syncLike(const QString &id, bool state)
{
    auto update = [this, &id, &state] (auto& tracklist) {
        if (auto* item = getItemById(tracklist, id))
            item->setLikeStatus(state);
    };

    update(this->liked_tracklist_);
    update(this->downloaded_tracklist_);
    update(this->familiar_tracklist_);
    update(this->history_tracklist_);
}

void User_Data::UserDataManager::syncDownload(const QString &id, bool state)
{
    auto update = [this, &id, &state] (auto& tracklist) {
        if (auto* item = getItemById(tracklist, id))
            item->setDownloadStatus(state);
    };

    update(this->liked_tracklist_);
    update(this->downloaded_tracklist_);
    update(this->familiar_tracklist_);
    update(this->history_tracklist_);
}