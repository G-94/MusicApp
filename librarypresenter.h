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
#include "songitem.h"

namespace Presenters {

class LibraryPresenter final : public QObject
{
    Q_OBJECT
    // QML_ELEMENT

private:

    // QML properties that can be read

    Q_PROPERTY(int          likedCounter      READ getLikedCounter       NOTIFY libraryChanged)
    Q_PROPERTY(int          downloadedCounter READ getDownloadedCounter  NOTIFY libraryChanged)
    Q_PROPERTY(int          historyCounter    READ getHistoryCounter     NOTIFY libraryChanged)
    Q_PROPERTY(Pages         currentPage       READ getCurrentPage        NOTIFY currentPageChanged)
    Q_PROPERTY(QVariantList tracks            READ getTracks             NOTIFY tracksChanged)

public:
    explicit LibraryPresenter(User_Data::UserDataManager* manager, QObject *parent = nullptr);

    enum class Pages {
        None,
        Liked,
        Downloaded,
        History
    };

    Q_ENUM(Pages)
private:

    User_Data::UserDataManager* manager_;

public:

    // getters

    int getLikedCounter() const;
    int getDownloadedCounter() const;
    int getHistoryCounter() const;
    Pages getCurrentPage() const;
    QVariantList getTracks() const;

public:

    // QML invocable actions

    Q_INVOKABLE void openLiked();
    Q_INVOKABLE void openDownloaded();
    Q_INVOKABLE void openHistory();
    Q_INVOKABLE void closePage();

    Q_INVOKABLE void updatePage();

private:

    QVariantList buildTracks();
    void setPage(Pages page);
    const QVector<Song::SongItem>* getTracklistByPage(Pages page) const;

private:

    // library states
    Pages current_page_ = LibraryPresenter::Pages::None;
    QVariantList tracks_;

signals:

    void libraryChanged();
    void currentPageChanged();
    void tracksChanged();

};

}

#endif // LIBRARYPRESENTER_H