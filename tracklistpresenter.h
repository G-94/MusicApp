/*

-------------------------------------------------------------------------

    Tracklist presenter is a only qml view interface obj that
        used loaders to get tracklist from other sources

-------------------------------------------------------------------------
*/

#ifndef TRACKLISTPRESENTER_H
#define TRACKLISTPRESENTER_H

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>
#include "songitem.h"

namespace Presenters {

class TracklistPresenter final : public QObject
{
    Q_OBJECT
    // QML_ELEMENT
private:

    Q_PROPERTY(QString      title    READ getTitle    NOTIFY titleChanged)
    Q_PROPERTY(QVariantList tracks   READ getTracks   NOTIFY tracksChanged)
    Q_PROPERTY(bool         loading  READ isLoading   NOTIFY loadingChanged)
    Q_PROPERTY(QString      errorMsg READ getError    NOTIFY error)

public:
    explicit TracklistPresenter(QObject *parent = nullptr);

public:

    // getters
    QString getTitle() const;
    QVariantList getTracks() const;
    bool isLoading() const;
    QString getError() const;

public:

    // setters (used by loaders)
    void setTitle(const QString& title);
    void setTracks(const QVector<Song::SongItem>& tracklist);
    void setLoading(bool state);
    void setError(const QString& err);

    void clear();

private:

    // presenter states
    QString title_;
    QVariantList tracks_;
    bool loading_ = false;
    QString error;

signals:

    void titleChanged();
    void tracksChanged();
    void loadingChanged();
    void errorChanged();
};

}

#endif // TRACKLISTPRESENTER_H