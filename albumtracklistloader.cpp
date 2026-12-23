#include "albumtracklistloader.h"

Loaders::AlbumTracklistLoader::AlbumTracklistLoader(Service::AlbumService *service,
    Presenters::TracklistPresenter *presenter, QObject *parent) :
    QObject{parent}, service_{service}, presenter_{presenter}
{
    QObject::connect(service, &Service::AlbumService::songsInAlbumLoaded,
                    this, &Loaders::AlbumTracklistLoader::onLoaded);
    QObject::connect(service, &Service::AlbumService::error,
                    this, &Loaders::AlbumTracklistLoader::onError);
}

void Loaders::AlbumTracklistLoader::load(const QString &id, const QString& title)
{
    presenter_->clear();
    presenter_->setTitle(title.isEmpty() ? "Альбом" : title);
    presenter_->setLoading(true);
    service_->getAlbumTracklist(id);
}

void Loaders::AlbumTracklistLoader::onLoaded(std::shared_ptr<QVector<Song::SongItem> > res)
{
    presenter_->setTracks(*res);
    presenter_->setLoading(false);
}

void Loaders::AlbumTracklistLoader::onError(const QString &msg)
{
    presenter_->setError(msg);
    presenter_->setLoading(false);
}
