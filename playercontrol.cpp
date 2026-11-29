#include "playercontrol.h"

MusicPlayer::PlayerControl::PlayerControl(MusicPlayer::Player *player,
    User_Data::UserDataManager *data_manager, User_Data::FileManager *file_manager, QObject *parent) :
    QObject(parent), player_(player), data_manager_(data_manager), file_manager_(file_manager)
{
    QObject::connect(player_, &MusicPlayer::Player::songFinished, this, &PlayerControl::onSongFinished);
    QObject::connect(player_, &MusicPlayer::Player::positionChanged, this, &PlayerControl::positionChanged);
    QObject::connect(player_, &MusicPlayer::Player::songLoaded, this, &PlayerControl::onSongLoaded);
}

bool MusicPlayer::PlayerControl::setTracklist(std::shared_ptr<QVector<Song::SongItem>> tracklist)
{
    is_radio_stream_ = false;
    if (not tracklist or tracklist->isEmpty()) {
        current_tracklist_.reset();
        current_song_idx_ = -1;
        emit tracklistChanged();
        return false;
    }

    this->current_tracklist_ = tracklist;
    current_song_idx_ = 0;
    emit tracklistChanged();
    return true;
}

bool MusicPlayer::PlayerControl::setRadio(const Radio::RadioItem &radio)
{
    is_radio_stream_ = true;
    return player_->setRadioStream(radio);
}

// -------------------------
//
//      player wrapper
//
// -------------------------

void MusicPlayer::PlayerControl::play()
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

bool MusicPlayer::PlayerControl::stop()
{
    emit stateChanged(false);
    return player_->stop();
}

bool MusicPlayer::PlayerControl::pause()
{
    emit stateChanged(false);
    return player_->pause();
}

void MusicPlayer::PlayerControl::setPosition(quint64 position)
{
    player_->setPosition(position);
}

void MusicPlayer::PlayerControl::nextSong()
{
    if (not current_tracklist_ or current_tracklist_->isEmpty()) return;

    if (current_song_idx_ + 1 >= this->current_tracklist_->size()) {
        current_song_idx_ = 0;
    } else {
        current_song_idx_ += 1;
    }
    emit trackChanged();
}

void MusicPlayer::PlayerControl::previousSong()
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

void MusicPlayer::PlayerControl::likeSong()
{
    std::optional<Song::SongItem> song = getCurrentSong();
    if (song != std::nullopt) {
        this->data_manager_->addLikedSong(*song);
        this->data_manager_->saveLikedDownloadedSongs();
    }
}

void MusicPlayer::PlayerControl::downloadSong()
{
    std::optional<Song::SongItem> song = getCurrentSong();
    if (song != std::nullopt) {
        this->data_manager_->addDownloadedSong(*song);
        this->data_manager_->saveLikedDownloadedSongs();
        QString song_title = song->getTitle() + " (" + song->getId() + ")" + ".mp3";
        this->file_manager_->download(song->getSourceUrl(), song_title);
    }
}

void MusicPlayer::PlayerControl::removeSongFromLiked()
{
    std::optional<Song::SongItem> song = getCurrentSong();
    if (song != std::nullopt) {
        this->data_manager_->removeSongFromLiked(*song);
        this->data_manager_->saveLikedDownloadedSongs();
    }
}

void MusicPlayer::PlayerControl::removeSongFromDownloaded()
{
    std::optional<Song::SongItem> song = getCurrentSong();
    if (song != std::nullopt) {
        this->data_manager_->removeSongFromDownloaded(*song);
        this->data_manager_->saveLikedDownloadedSongs();
        //this->file_manager_->remove(song->getId());
    }
}

// -------------------------
//
//          getters
//
// -------------------------

std::optional<Song::SongItem> MusicPlayer::PlayerControl::getCurrentSong() const
{
    if (!current_tracklist_ or current_song_idx_ < 0 or
        current_song_idx_ >= current_tracklist_->size()) return std::nullopt;

    return this->current_tracklist_->at(this->current_song_idx_);
}

bool MusicPlayer::PlayerControl::isRadioStream() const noexcept
{
    return is_radio_stream_;
}

// -------------------------
//
//          slots
//
// -------------------------

void MusicPlayer::PlayerControl::onSongFinished()
{
    nextSong();
    emit trackFinished();
    play();
}

void MusicPlayer::PlayerControl::onSongLoaded()
{
    if (not player_->play()) {
        emit error("Cannot play loaded song");
        return;
    }
    emit trackSetupSuccesfuly();
    emit stateChanged(true);
}