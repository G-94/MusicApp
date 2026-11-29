#include "playercontrol.h"


MusicPlayer::PlayerControl::PlayerControl(MusicPlayer::Player *player,
    User_Data::UserDataManager *data_manager, User_Data::FileManager *file_manager, QObject *parent) :
    QObject(parent), player_(player), data_manager_(data_manager), file_manager_(file_manager)
{
    QObject::connect(player_, &MusicPlayer::Player::songFinished, this, &PlayerControl::onSongFinished);
}

bool MusicPlayer::PlayerControl::setTracklist(std::shared_ptr<QVector<Song::SongItem>> tracklist)
{
    if (not tracklist) {
        current_tracklist_.reset();
        current_song_idx_ = -1;
        emit tracklistChanged();
        return false;
    }

    this->current_tracklist_ = tracklist;
    return true;
}

bool MusicPlayer::PlayerControl::setRadio(const Radio::RadioItem &radio)
{
    return player_->setRadioStream(radio);
}

// -------------------------
//
//      player wrapper
//
// -------------------------

bool MusicPlayer::PlayerControl::play()
{
    this->data_manager_->addSongToHistory(getCurrentSong());
    this->data_manager_->addFamiliarSong(getCurrentSong());

    QString song_id = getCurrentSong().getId();

    this->data_manager_->incrementFamiliarSongCounter(song_id);
    this->data_manager_->incrementDownloadedSongCounter(song_id);
    this->data_manager_->incrementLikedSongCounter(song_id);

    return player_->play();
}

bool MusicPlayer::PlayerControl::stop()
{
    return player_->stop();
}

bool MusicPlayer::PlayerControl::pause()
{
    return player_->pause();
}

void MusicPlayer::PlayerControl::setPosition(quint64 position)
{
    player_->setPosition(position);
}

void MusicPlayer::PlayerControl::nextSong()
{
    if (current_song_idx_ + 1 >= this->current_tracklist_->size()) {
        current_song_idx_ = 0;
    } else {
        current_song_idx_ += 1;
    }
}

void MusicPlayer::PlayerControl::previousSong()
{
    if (current_song_idx_ == 0) {
        if (not this->current_tracklist_->empty())
            current_song_idx_ = this->current_tracklist_->size() - 1;
    } else {
        current_song_idx_ -= 1;
    }
}

// -------------------------
//
//   collections changers
//
// -------------------------

void MusicPlayer::PlayerControl::likeSong()
{
    this->data_manager_->addLikedSong(getCurrentSong());
    this->data_manager_->saveLikedDownloadedSongs();
}

void MusicPlayer::PlayerControl::downloadSong()
{
    this->data_manager_->addDownloadedSong(getCurrentSong());
    this->data_manager_->saveLikedDownloadedSongs();
}

void MusicPlayer::PlayerControl::removeSongFromLiked()
{
    this->data_manager_->removeSongFromLiked(getCurrentSong());
}

void MusicPlayer::PlayerControl::removeSongFromDownloaded()
{
    this->data_manager_->removeSongFromDownloaded(getCurrentSong());
}

// -------------------------
//
//          getters
//
// -------------------------

Song::SongItem MusicPlayer::PlayerControl::getCurrentSong() const
{
    return this->current_tracklist_->at(this->current_song_idx_);
}

void MusicPlayer::PlayerControl::onSongFinished()
{
    nextSong();
}