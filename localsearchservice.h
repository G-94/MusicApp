/*

-------------------------------------------------------------------------

    LocalSearchService is used to make
        the local search in user's collection,
        find songs, albums snd artists from userdatamanager

-------------------------------------------------------------------------

*/

#ifndef LOCALSEARCHSERVICE_H
#define LOCALSEARCHSERVICE_H

#include <QObject>
#include <QVector>
#include <QString>
#include <algorithm>

#include "songitem.h"
#include "artistitem.h"
#include "albumitem.h"
#include "collectionitem.h"
#include "radioitem.h"
#include "genreitem.h"

namespace Service {

class LocalSearchService final : public QObject
{
    Q_OBJECT
public:
    explicit LocalSearchService(QObject *parent = nullptr);

    QVector<Song::SongItem> findInTracklist(const QString& query, const QVector<Song::SongItem>& items);
    QVector<Artists::ArtistItem> findInArtists(const QString& query, const QVector<Artists::ArtistItem>& items);
    QVector<Collection::CollectionItem> findInCollections(const QString& query, const QVector<Collection::CollectionItem>& items);
    QVector<Album::AlbumItem> findInAlbums(const QString& query, const QVector<Album::AlbumItem>& items);
    QVector<Radio::RadioItem> findInRadios(const QString& query, const QVector<Radio::RadioItem>& items);
    QVector<Genre::GenreItem> findInGenres(const QString& query, const QVector<Genre::GenreItem>& items);

private:

    template <typename Container, typename Predicate>
    static QVector<typename Container::value_type> findIn(const Container& items, Predicate pred) {
        QVector<typename Container::value_type> result;
        std::copy_if(items.begin(), items.end(), std::back_inserter(result), pred);
        return result;
    }

};

}

#endif // LOCALSEARCHSERVICE_H
