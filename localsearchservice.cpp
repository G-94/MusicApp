#include "localsearchservice.h"

Service::LocalSearchService::LocalSearchService(QObject *parent) :
    QObject(parent)
{}

QVector<Song::SongItem> Service::LocalSearchService::findInTracklist(const QString &query, const QVector<Song::SongItem> &items)
{
    const QString query_low = query.toLower();
    return findIn(items, [&query_low](const Song::SongItem& item) {
       return item.getTitle().toLower().contains(query_low) or
               item.getAuthor().toLower().contains(query_low);
    });
}

QVector<Artists::ArtistItem> Service::LocalSearchService::findInArtists(const QString &query, const QVector<Artists::ArtistItem> &items)
{
    const QString query_low = query.toLower();
    return findIn(items, [&query_low](const Artists::ArtistItem& item) {
        return item.getName().toLower().contains(query_low);
    });
}

QVector<Collection::CollectionItem> Service::LocalSearchService::findInCollections(const QString &query, const QVector<Collection::CollectionItem> &items)
{
    const QString query_low = query.toLower();
    return findIn(items, [&query_low](const Collection::CollectionItem& item) {
        return item.getTitle().toLower().contains(query_low);
    });
}

QVector<Album::AlbumItem> Service::LocalSearchService::findInAlbums(const QString &query, const QVector<Album::AlbumItem> &items)
{
    const QString query_low = query.toLower();
    return findIn(items, [&query_low](const Album::AlbumItem& item) {
        return item.getTitle().toLower().contains(query_low) or
               item.getYear() == query_low;
    });
}

QVector<Radio::RadioItem> Service::LocalSearchService::findInRadios(const QString &query, const QVector<Radio::RadioItem> &items)
{
    const QString query_low = query.toLower();
    return findIn(items, [&query_low](const Radio::RadioItem& item) {
        return item.getTitle().toLower().contains(query_low);
    });
}

QVector<Genre::GenreItem> Service::LocalSearchService::findInGenres(const QString &query, const QVector<Genre::GenreItem> &items)
{
    const QString query_low = query.toLower();
    return findIn(items, [&query_low](const Genre::GenreItem& item) {
        return item.getTitle().toLower().contains(query_low);
    });
}