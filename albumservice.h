/*

-------------------------------------------------------------------------

    AlbumService is used to make
        only album queries to api, find songs in album

-------------------------------------------------------------------------

*/

#ifndef ALBUMSERVICE_H
#define ALBUMSERVICE_H

#include <QObject>
#include <QString>
#include <QVector>

#include "musicapi.h"

namespace Service {

class AlbumService final : public QObject
{
    Q_OBJECT
public:

    explicit AlbumService(Api::MusicApi* api, QObject *parent = nullptr);

    void getAlbumTracklist(const QString& id);

private:

    Api::MusicApi* api_;

signals:

    void songsInAlbumLoaded(std::shared_ptr<QVector<Song::SongItem>> result);
    void error(QString msg);
};

}

#endif // ALBUMSERVICE_H