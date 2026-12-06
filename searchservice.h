/*

-------------------------------------------------------------------------

    SearchService is used to make
        only search songs, albums, artists queries to api

-------------------------------------------------------------------------

*/

#ifndef SEARCHSERVICE_H
#define SEARCHSERVICE_H

#include <QObject>
#include <QVector>
#include <QString>

#include "musicapi.h"
#include "songitem.h"
#include "artistitem.h"
#include "albumitem.h"

namespace Service {

class SearchService final : public QObject
{
    Q_OBJECT
public:
    explicit SearchService(Api::MusicApi* api, QObject *parent = nullptr);

    void search(QString query);

private:

    Api::MusicApi* api_;

signals:

    void songsOnePageFind(std::shared_ptr<QVector<Song::SongItem>> result);
    void songsFind(std::shared_ptr<QVector<Song::SongItem>> result);
    void artistsFind(std::shared_ptr<QVector<Artists::ArtistItem>> result);
    void albumsFind(std::shared_ptr<QVector<Album::AlbumItem>> result);

    void error(QString msg);
};

}

#endif // SEARCHSERVICE_H