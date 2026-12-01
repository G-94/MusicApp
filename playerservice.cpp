#include "playerservice.h"

MusicPlayer::PlayerService::PlayerService(MusicPlayer::Player *player,
    User_Data::UserDataManager *data_manager, User_Data::FileManager *file_manager, QObject *parent) :
    QObject(parent), player_(player), data_manager_(data_manager), file_manager_(file_manager)
{
    retry_timer_ = new QTimer(this);
    retry_timer_->setSingleShot(true);
    retry_timer_->setInterval(2000);

    QObject::connect(retry_timer_, &QTimer::timeout, this, &PlayerService::onRetryTimerTimeout);
    QObject::connect(player_, &MusicPlayer::Player::errorOccurred, this, &PlayerService::onErrorOccured);
    QObject::connect(player_, &MusicPlayer::Player::songFinished, this, &PlayerService::onSongFinished);
    QObject::connect(player_, &MusicPlayer::Player::positionChanged, this, &PlayerService::positionChanged);
    QObject::connect(player_, &MusicPlayer::Player::songLoaded, this, &PlayerService::onSongLoaded);
}

bool MusicPlayer::PlayerService::setTracklist(std::shared_ptr<QVector<Song::SongItem>> tracklist, int song_id)
{
    is_radio_stream_ = false;
    if (not tracklist or tracklist->isEmpty()) {
        current_tracklist_.reset();
        current_song_idx_ = -1;
        emit tracklistChanged();
        return false;
    }

    this->current_tracklist_ = tracklist;
    current_song_idx_ = song_id;
    emit tracklistChanged();
    return true;
}

bool MusicPlayer::PlayerService::setRadio(const Radio::RadioItem &radio)
{
    is_radio_stream_ = true;
    this->data_manager_->addFamiliarRadio(radio);
    this->data_manager_->incrementFamiliarRadioCounter(radio.getId());
    this->data_manager_->saveFamiliarRadios();
    return player_->setRadioStream(radio);
}

// -------------------------
//
//      player wrapper
//
// -------------------------

void MusicPlayer::PlayerService::play()
{
    if (is_radio_stream_) {
        if (not player_->play()) {
            emit error("Cannot play radioStream");
            return;
        }
        return;
    }

    std::optional<Song::SongItem> song = getCurrentSong();
    if (song == std::nullopt) {
        emit error("No existing song in play");
        return;
    }

    this->data_manager_->addSongToHistory(*song);
    this->data_manager_->addFamiliarSong(*song);

    QString song_id = (*song).getId();

    this->data_manager_->incrementFamiliarSongCounter(song_id);
    this->data_manager_->incrementDownloadedSongCounter(song_id);
    this->data_manager_->incrementLikedSongCounter(song_id);

    if (not player_->setSong(*song)) {
        emit error("Cannot setSong in player");
        return;
    }
}

bool MusicPlayer::PlayerService::stop()
{
    emit stateChanged(false);
    return player_->stop();
}

bool MusicPlayer::PlayerService::pause()
{
    emit stateChanged(false);
    return player_->pause();
}

void MusicPlayer::PlayerService::setPosition(quint64 position)
{
    player_->setPosition(position);
}

void MusicPlayer::PlayerService::nextSong()
{
    if (not current_tracklist_ or current_tracklist_->isEmpty()) return;

    if (current_song_idx_ + 1 >= this->current_tracklist_->size()) {
        current_song_idx_ = 0;
    } else {
        current_song_idx_ += 1;
    }
    emit trackChanged();
}

void MusicPlayer::PlayerService::previousSong()
{
    if (not current_tracklist_ or current_tracklist_->isEmpty()) return;

    if (current_song_idx_ == 0) {
        current_song_idx_ = this->current_tracklist_->size() - 1;
    } else {
        current_song_idx_ -= 1;
    }
    emit trackChanged();
}

// -------------------------
//
//   collections changers
//
// -------------------------

void MusicPlayer::PlayerService::likeSong()
{
    std::optional<Song::SongItem> song = getCurrentSong();
    if (song != std::nullopt) {
        this->data_manager_->addLikedSong(*song);
        this->data_manager_->syncLike(song->getId(), true);
        this->data_manager_->saveLikedDownloadedSongs();
    }
}

void MusicPlayer::PlayerService::downloadSong()
{
    std::optional<Song::SongItem> song = getCurrentSong();
    if (song != std::nullopt) {
        this->data_manager_->addDownloadedSong(*song);
        this->data_manager_->syncDownload(song->getId(), true);
        this->data_manager_->saveLikedDownloadedSongs();

        QString song_title = song->getTitle() + " (" + song->getId() + ")" + ".mp3";
        this->file_manager_->download(song->getSourceUrl(), song_title);
    }
}

void MusicPlayer::PlayerService::removeSongFromLiked()
{
    std::optional<Song::SongItem> song = getCurrentSong();
    if (song != std::nullopt) {
        this->data_manager_->removeSongFromLiked(*song);
        this->data_manager_->syncLike(song->getId(), false);
        this->data_manager_->saveLikedDownloadedSongs();
    }
}

void MusicPlayer::PlayerService::removeSongFromDownloaded()
{
    std::optional<Song::SongItem> song = getCurrentSong();
    if (song != std::nullopt) {
        this->data_manager_->removeSongFromDownloaded(*song);
        this->data_manager_->syncDownload(song->getId(), false);
        this->data_manager_->saveLikedDownloadedSongs();

        QString song_title = song->getTitle() + " (" + song->getId() + ")" + ".mp3";
        this->file_manager_->remove(song_title);
    }
}

// -------------------------
//
//          getters
//
// -------------------------

std::optional<Song::SongItem> MusicPlayer::PlayerService::getCurrentSong() const
{
    if (!current_tracklist_ or current_song_idx_ < 0 or
        current_song_idx_ >= current_tracklist_->size()) return std::nullopt;

    return this->current_tracklist_->at(this->current_song_idx_);
}

bool MusicPlayer::PlayerService::isRadioStream() const noexcept
{
    return is_radio_stream_;
}

void MusicPlayer::PlayerService::setRandomCurrentSong()
{
    int random_idx;
    do {
        random_idx = QRandomGenerator::global()->bounded(current_tracklist_->size());
    } while (random_idx == current_song_idx_);
    current_song_idx_ = random_idx;
    emit trackChanged();
}

// -------------------------
//
//          slots
//
// -------------------------

void MusicPlayer::PlayerService::onSongFinished()
{
    nextSong();
    emit trackFinished();
    play();
}

void MusicPlayer::PlayerService::onSongLoaded()
{
    if (not player_->play()) {
        emit error("Cannot play loaded song");
        return;
    }

    retry_attempts_ = 0;

    if (last_pos_ > 0) {
        player_->setPosition(last_pos_);
        last_pos_ = 0;
    }

    emit trackSetupSuccesfuly();
    emit stateChanged(true);
}

void MusicPlayer::PlayerService::onErrorOccured(QMediaPlayer::Error err, const QString &msg)
{
    if (err == QMediaPlayer::NetworkError or err == QMediaPlayer::ResourceError) {
        std::optional<Song::SongItem> song = getCurrentSong();
        if (song != std::nullopt) {
            last_song_ = *song;
            last_pos_ = player_->getPosition();
            if (!retry_timer_->isActive()) {
                retry_timer_->start();
            }
        }
    }
}

void MusicPlayer::PlayerService::onRetryTimerTimeout()
{
    if (retry_attempts_ >= 3) { // максимум 3 попытки
        emit error("Cannot connect again");
        return;
    }
    ++retry_attempts_;

    if (not player_->setSong(*last_song_)) {
        emit error("Cannot connect again cant setSong to player");
        return;
    }
}