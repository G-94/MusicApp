/*

-------------------------------------------------------------------------

    GenreService is used to make
        only genre queries to api, find songs in them

-------------------------------------------------------------------------

*/

#ifndef GENRESERVICE_H
#define GENRESERVICE_H

#include <QObject>
#include <QString>
#include <QVector>

#include "musicapi.h"

namespace Service {

class GenreService final : public QObject
{
    Q_OBJECT
public:
    explicit GenreService(Api::MusicApi* api, QObject *parent = nullptr);

    void getGenreTracklist(const QString& id);

private:

    Api::MusicApi* api_;

signals:

    void songsByGenreLoaded(std::shared_ptr<QVector<Song::SongItem>> result);
    void error(QString msg);
};

}

#endif // GENRESERVICE_H
