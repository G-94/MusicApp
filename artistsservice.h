/*

-------------------------------------------------------------------------

    ArtistsService is used to make
        only artists queries to api, find artist songs

-------------------------------------------------------------------------

*/

#ifndef ARTISTSSERVICE_H
#define ARTISTSSERVICE_H

#include <QObject>
#include <QString>
#include <QVector>

#include "musicapi.h"

namespace Service {

class ArtistsService : public QObject
{
    Q_OBJECT
public:
    explicit ArtistsService(Api::MusicApi* api, QObject *parent = nullptr);

    void getArtistTracklist(const QString& id);

private:

    Api::MusicApi* api_;

signals:

    void songsByArtistLoaded(std::shared_ptr<QVector<Song::SongItem>> result);
    void error(QString msg);

};

}

#endif // ARTISTSSERVICE_H