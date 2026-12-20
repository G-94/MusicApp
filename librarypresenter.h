/*

-------------------------------------------------------------------------

    Library presenter is a layer between qml and local user library
        services -> userdatamanegr
    used to react on user actions in ui

-------------------------------------------------------------------------

*/

#ifndef LIBRARYPRESENTER_H
#define LIBRARYPRESENTER_H

#include <QObject>
#include <QQmlEngine>

#include "userdatamanager.h"

namespace Presenters {

class LibraryPresenter final : public QObject
{
    Q_OBJECT
    // QML_ELEMENT


public:
    explicit LibraryPresenter(User_Data::UserDataManager* manager, QObject *parent = nullptr);

signals:
};

}

#endif // LIBRARYPRESENTER_H