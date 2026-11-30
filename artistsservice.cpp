#include "artistsservice.h"

Service::ArtistsService::ArtistsService(Api::MusicApi *api, QObject *parent) :
    QObject(parent), api_(api)
{
    QObject::connect(api, &Api::MusicApi::songsByArtistLoaded, this, &Service::ArtistsService::songsByArtistLoaded);
    QObject::connect(api, &Api::MusicApi::loadingSongsFailed, this, &Service::ArtistsService::error);
}

void Service::ArtistsService::getArtistCollection(const QString &id)
{
    api_->getSongsByArtist(id);
}
