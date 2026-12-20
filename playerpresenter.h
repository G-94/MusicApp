/*

-------------------------------------------------------------------------

    Player presenter is a layer between qml and player service
        used to react on user actions in ui

-------------------------------------------------------------------------

*/

#ifndef PLAYERPRESENTER_H
#define PLAYERPRESENTER_H

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

#include "playerservice.h"
#include "helperfunctions.h"
#include "songitem.h"

namespace Presenters {

class PlayerPresenter final : public QObject
{
    Q_OBJECT
    // QML_ELEMENT

private:

    // QML properties that can be read

    Q_PROPERTY(QString currentTitle         READ getCurrentSongTitle        NOTIFY currentTrackChanged)
    Q_PROPERTY(QString currentAuthor        READ getCurrentSongAuthor       NOTIFY currentTrackChanged)
    Q_PROPERTY(QString currentTextDuration  READ getCurrentSongTextDuration NOTIFY currentTrackChanged)
    Q_PROPERTY(QString currentId            READ getCurrentSongId           NOTIFY currentTrackChanged)

    Q_PROPERTY(qint64  currentDuration      READ getCurrentSongDuration     NOTIFY currentTrackChanged)
    Q_PROPERTY(qint64  currentPosition      READ getCurrentSongPosition     NOTIFY positionChanged)
    Q_PROPERTY(qreal   progress             READ progress                   NOTIFY positionChanged)

    Q_PROPERTY(bool    playing              READ isPlaying                  NOTIFY playingChanged)
    Q_PROPERTY(bool    isRadio              READ isRadio                    NOTIFY currentTrackChanged)

    Q_PROPERTY(QString errorMsg             READ getErrorMsg                NOTIFY error)


public:
    explicit PlayerPresenter(Service::PlayerService* player_service, QObject *parent = nullptr);

public:

    // getters
    QString getCurrentSongTitle() const;
    QString getCurrentSongAuthor() const;
    QString getCurrentSongTextDuration() const;
    QString getCurrentSongId() const;

    qint64 getCurrentSongDuration() const;
    qint64 getCurrentSongPosition() const;

    // get current progress pos
    qreal progress() const;

    bool isPlaying() const;
    bool isRadio() const;

    QString getErrorMsg() const;

private:

    void loadCurrentSongsStates();

public:

    // QML invocable actions

    Q_INVOKABLE void play();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void togglePlay();
    Q_INVOKABLE void next();
    Q_INVOKABLE void previous();
    Q_INVOKABLE void seek(qint64 pos);

    Q_INVOKABLE void like();
    Q_INVOKABLE void download();
    Q_INVOKABLE void removeFromLiked();
    Q_INVOKABLE void removeFromDownloaded();

private slots:

    void onTrackChanged();
    void onPositionChanged(qint64 pos);
    void onStateChanged(bool playing);
    void onError(const QString& msg);
    void onTrackFinished();

private:

    Service::PlayerService* player_service_;

    // current song states
    QString s_title_;
    QString s_author_;
    QString s_text_duration_;
    QString s_id_;
    qint64 s_duration_ = 0;
    qint64 s_position_ = 0;

    bool s_playing_ = false;
    bool s_is_radio_ = false;

    QString error_;

signals:

    void currentTrackChanged();
    void positionChanged();
    void playingChanged();
    void error();

};

}

#endif // PLAYERPRESENTER_H