#include "collectionservice.h"

Service::CollectionService::CollectionService(Api::MusicApi *api, QObject *parent) :
    QObject(parent), api_(api)
{
    QObject::connect(api, &Api::MusicApi::collectionsListLoaded, this, &Service::CollectionService::collectionsLoaded);
    QObject::connect(api, &Api::MusicApi::songsCollectionLoaded, this, &Service::CollectionService::songsInCollectionLoaded);
    QObject::connect(api, &Api::MusicApi::loadingCollectionsFailed, this, &Service::CollectionService::error);
    QObject::connect(api, &Api::MusicApi::loadingSongsFailed, this, &Service::CollectionService::error);
}

void Service::CollectionService::loadCollections()
{
    api_->getCollections();
}

void Service::CollectionService::getCollectionTracklist(const QString &id)
{
    api_->getSongsCollection(id);
}