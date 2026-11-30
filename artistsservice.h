/*

-------------------------------------------------------------------------

    ArtistsService is used to make
        only artists queries to api

-------------------------------------------------------------------------

*/

#ifndef ARTISTSSERVICE_H
#define ARTISTSSERVICE_H

#include <QObject>
#include <QString>
#include <QVector>

#include "musicapi.h"
#include "artistitem.h"

namespace Service {

class ArtistsService : public QObject
{
    Q_OBJECT
public:
    explicit ArtistsService(Api::MusicApi* api, QObject *parent = nullptr);

    void getArtistCollection(const QString& id);

private:

    Api::MusicApi* api_;

signals:

    void songsByArtistLoaded(std::shared_ptr<QVector<Artists::ArtistItem>> result);
    void error(QString msg);

};

}

#endif // ARTISTSSERVICE_H