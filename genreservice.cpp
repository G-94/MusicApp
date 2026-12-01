#include "genreservice.h"

Service::GenreService::GenreService(Api::MusicApi *api, QObject *parent) :
    QObject(parent), api_(api)
{
    QObject::connect(api_, &Api::MusicApi::songsByGenreLoaded, this, &Service::GenreService::songsByGenreLoaded);
    QObject::connect(api_, &Api::MusicApi::loadingSongsFailed, this, &Service::GenreService::error);
}

void Service::GenreService::getGenreTracklist(const QString &id)
{
    api_->getSongsByGenre(id);
}