/*

-------------------------------------------------------------------------

    Album tracklist loader is used to be layer to construct tracklist
        presetner of tracks that was get in service

-------------------------------------------------------------------------

*/


#ifndef ALBUMTRACKLISTLOADER_H
#define ALBUMTRACKLISTLOADER_H

#include <QObject>
#include <QVector>

#include "albumservice.h"
#include "songitem.h"
#include "tracklistpresenter.h"

namespace Loaders {

class AlbumTracklistLoader : public QObject
{
    Q_OBJECT
public:
    explicit AlbumTracklistLoader(Service::AlbumService* service,
        Presenters::TracklistPresenter* presenter,
        QObject *parent = nullptr
    );

    void load(const QString& id, const QString& title = {});

private:

    Service::AlbumService* service_;
    Presenters::TracklistPresenter* presenter_;

private slots:

    void onLoaded(std::shared_ptr<QVector<Song::SongItem>> res);
    void onError(const QString& msg);
};

}

#endif // ALBUMTRACKLISTLOADER_H