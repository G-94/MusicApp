#include "searchservice.h"

Service::SearchService::SearchService(Api::MusicApi *api, QObject *parent) :
    QObject(parent), api_(api)
{
    QObject::connect(api, &Api::MusicApi::songsByQueryLoaded, this, &Service::SearchService::songsFind);
    QObject::connect(api, &Api::MusicApi::songsByQueryOnePageLoaded, this, &Service::SearchService::songsOnePageFind);
    QObject::connect(api, &Api::MusicApi::artistsListLoaded, this, &Service::SearchService::artistsFind);
    QObject::connect(api, &Api::MusicApi::albumsListLoaded, this, &Service::SearchService::albumsFind);
    QObject::connect(api, &Api::MusicApi::loadingAlbumsFailed, this, &Service::SearchService::error);
    QObject::connect(api, &Api::MusicApi::loadingArtistsFailed, this, &Service::SearchService::error);
    QObject::connect(api, &Api::MusicApi::loadingSongsFailed, this, &Service::SearchService::error);
}

void Service::SearchService::search(QString query)
{
    api_->getSongsArtistsAlbumsByQuery(query, true);
    api_->getSongsByQuery(query);
}