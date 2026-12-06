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

#include "userdatamanager.h"
#include "songitem.h"
#include "artistitem.h"
#include "albumitem.h"
#include "collectionitem.h"
#include "radioitem.h"
#include "genreitem.h"

namespace Service {

class LocalSearchService : public QObject
{
    Q_OBJECT
public:
    explicit LocalSearchService(User_Data::UserDataManager* manager, QObject *parent = nullptr);

    QVector<Song::SongItem> findInLiked(const QString& query) const;
    QVector<Song::SongItem> findInDownloaded(const QString& query) const;
    QVector<Artists::ArtistItem> findInArtists(const QString& query) const;
    QVector<Collection::CollectionItem> findInCollections(const QString& query) const;
    QVector<Album::AlbumItem> findInAlbums(const QString& query) const;
    QVector<Radio::RadioItem> findInRadios(const QString& query) const;
    QVector<Genre::GenreItem> findInGenres(const QString& query) const;

private:

    User_Data::UserDataManager* manager_;

};

}

#endif // LOCALSEARCHSERVICE_H
