/*

-------------------------------------------------------------------------

    LocalSearchService is used to make
        the local search in user's collection,
        find songs, albums snd artists from userdatamanager

-------------------------------------------------------------------------

*/

#ifndef LOCALSEARCHSERVICE_H
#define LOCALSEARCHSERVICE_H

#include <QObject>
#include <QVector>
#include <QString>

#include "musicapi.h"
#include "songitem.h"
#include "artistitem.h"
#include "albumitem.h"

namespace Service {

class LocalSearchService : public QObject
{
    Q_OBJECT
public:
    explicit LocalSearchService(QObject *parent = nullptr);

signals:
};

}

#endif // LOCALSEARCHSERVICE_H
