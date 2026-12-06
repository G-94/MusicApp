/*

-------------------------------------------------------------------------

    CollectionService is used to make
        only collections queries to api,
            find songs in collection, load collections

-------------------------------------------------------------------------

*/

#ifndef COLLECTIONSERVICE_H
#define COLLECTIONSERVICE_H

#include <QObject>
#include <QString>
#include <QVector>

#include "musicapi.h"
#include "collectionitem.h"

namespace Service {

class CollectionService final : public QObject
{
    Q_OBJECT
public:
    explicit CollectionService(Api::MusicApi* api, QObject *parent = nullptr);

    void loadCollections();
    void getCollectionTracklist(const QString& id);

private:

    Api::MusicApi* api_;

signals:

    void collectionsLoaded(std::shared_ptr<QVector<Collection::CollectionItem>> result);
    void songsInCollectionLoaded(std::shared_ptr<QVector<Song::SongItem>> result);
    void error(QString msg);
};

}

#endif // COLLECTIONSERVICE_H