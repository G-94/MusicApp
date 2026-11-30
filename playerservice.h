/*

-------------------------------------------------------------------------

    PlayerService class is used to be wrapper of
        simple player class
    Include file manager and current states data manager
    Include tracklist control

-------------------------------------------------------------------------

*/

#ifndef PLAYERSERVICE_H
#define PLAYERSERVICE_H

#include <QObject>
#include <QString>
#include <QVector>
#include <QRandomGenerator>
#include <QTimer>

#include "songitem.h"
#include "radioitem.h"
#include "filemanager.h"
#include "userdatamanager.h"
#include "player.h"

namespace MusicPlayer {

class PlayerService final : public QObject
{
    Q_OBJECT
public:
    explicit PlayerService(MusicPlayer::Player* player, User_Data::UserDataManager* data_manager,
        User_Data::FileManager* file_manager, QObject* parent = nullptr);

private:

    MusicPlayer::Player* player_;
    User_Data::UserDataManager* data_manager_;
    User_Data::FileManager* file_manager_;

    std::shared_ptr<QVector<Song::SongItem>> current_tracklist_;
    int current_song_idx_ = -1;

    bool is_radio_stream_ = false;

private:

    // timer if errorOccured while song played
    QTimer* retry_timer_ = nullptr;
    int retry_attempts_ = 0;
    std::optional<Song::SongItem> last_song_;
    quint64 last_pos_;

public:

    // set tracklist to player_, uses shared ptr to move
    //    tracklist fast from other classes and structures
    bool setTracklist(std::shared_ptr<QVector<Song::SongItem>> tracklist, int song_id = 0);
    bool setRadio(const Radio::RadioItem& radio);

public:

    // player wrappers

    void play();
    bool stop();
    bool pause();
    void setPosition(quint64 position);

    void nextSong();
    void previousSong();

    void likeSong();
    void downloadSong();

    void removeSongFromLiked();
    void removeSongFromDownloaded();

public:

    // getters

    std::optional<Song::SongItem> getCurrentSong() const;
    bool isRadioStream() const noexcept;

    // used in streams
    void setRandomCurrentSong();

private slots:

    void onSongFinished();
    void onSongLoaded();
    void onErrorOccured(QMediaPlayer::Error err, const QString& msg);
    void onRetryTimerTimeout();

signals:

    void trackChanged();
    void tracklistChanged();
    void positionChanged(qint64 position);
    void stateChanged(bool playing);
    void trackSetupSuccesfuly();
    void trackFinished();
    void error(const QString& msg);

};

}

#endif // PLAYERSERVICE_H
