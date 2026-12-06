#include "localsearchservice.h"

Service::LocalSearchService::LocalSearchService(User_Data::UserDataManager *manager, QObject *parent) :
    QObject(parent), manager_(manager)
{}

QVector<Song::SongItem> Service::LocalSearchService::findInLiked(const QString &query) const
{
    const QString query_low = query.toLower();
    QVector<Song::SongItem> result;
    const QVector<Song::SongItem>& tracklist = this->manager_->getLikedTracklist();
    std::copy_if(tracklist.begin(), tracklist.end(), result.begin(), [&query_low](const Song::SongItem& item) {
        return item.getTitle().toLower() == query_low or
               item.getAuthor().toLower() == query_low;
    });
    return result;
}

QVector<Song::SongItem> Service::LocalSearchService::findInDownloaded(const QString &query) const
{

}

QVector<Artists::ArtistItem> Service::LocalSearchService::findInArtists(const QString &query) const
{

}

QVector<Collection::CollectionItem> Service::LocalSearchService::findInCollections(const QString &query) const
{

}

QVector<Album::AlbumItem> Service::LocalSearchService::findInAlbums(const QString &query) const
{

}

QVector<Radio::RadioItem> Service::LocalSearchService::findInRadios(const QString &query) const
{

}

QVector<Genre::GenreItem> Service::LocalSearchService::findInGenres(const QString &query) const
{

}