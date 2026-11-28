#include "playercontrol.h"


PlayerControl::PlayerControl(MusicPlayer::Player *player,
    User_Data::UserDataManager *data_manager, User_Data::FileManager *file_manager, QObject *parent) :
    QObject(parent), player_(player), data_manager_(data_manager), file_manager_(file_manager)
{}

bool PlayerControl::setTracklist(std::shared_ptr<QVector<Song::SongItem>> tracklist)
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

bool PlayerControl::setRadio(const Radio::RadioItem &radio)
{
    return player_->setRadioStream(radio);
}

// -------------------------
//
//      player wrapper
//
// -------------------------

bool PlayerControl::play()
{
    this->data_manager_->addSongToHistory(getCurrentSong());
    this->data_manager_->addFamiliarSong(getCurrentSong());

    QString song_id = getCurrentSong().getId();

    this->data_manager_->incrementFamiliarSongCounter(song_id);
    this->data_manager_->incrementDownloadedSongCounter(song_id);
    this->data_manager_->incrementLikedSongCounter(song_id);

    return player_->play();
}

bool PlayerControl::stop()
{
    return player_->stop();
}

bool PlayerControl::pause()
{
    return player_->pause();
}

void PlayerControl::setPosition(quint64 position)
{
    player_->setPosition(position);
}

void PlayerControl::nextSong()
{
    if (current_song_idx_ + 1 >= this->current_tracklist_->size()) {
        current_song_idx_ = 0;
    } else {
        current_song_idx_ += 1;
    }
}

void PlayerControl::previousSong()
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

void PlayerControl::likeSong()
{
    this->data_manager_->addLikedSong(getCurrentSong());
    this->data_manager_->saveLikedDownloadedSongs();
}

void PlayerControl::downloadSong()
{
    this->data_manager_->addDownloadedSong(getCurrentSong());
    this->data_manager_->saveLikedDownloadedSongs();
}

void PlayerControl::removeSongFromLiked()
{
    this->data_manager_->removeSongFromLiked(getCurrentSong());
}

void PlayerControl::removeSongFromDownloaded()
{
    this->data_manager_->removeSongFromDownloaded(getCurrentSong());
}

// -------------------------
//
//          getters
//
// -------------------------

Song::SongItem PlayerControl::getCurrentSong() const
{
    return this->current_tracklist_->at(this->current_song_idx_);
}