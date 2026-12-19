#include "playerpresenter.h"

Presenters::PlayerPresenter::PlayerPresenter(Service::PlayerService *player_service, QObject *parent) :
    QObject{parent}, player_service_{player_service}
{
    connect(player_service_, &Service::PlayerService::trackChanged, this, &PlayerPresenter::onTrackChanged);
    connect(player_service_, &Service::PlayerService::positionChanged, this, &PlayerPresenter::onPositionChanged);
    connect(player_service_, &Service::PlayerService::stateChanged, this, &PlayerPresenter::onStateChanged);
    connect(player_service_, &Service::PlayerService::error, this, &PlayerPresenter::onError);
    connect(player_service_, &Service::PlayerService::trackFinished, this, &PlayerPresenter::onTrackFinished);
}

// -------------------------
//
//         getters
//
// -------------------------

QString Presenters::PlayerPresenter::getCurrentSongTitle() const
{
    return s_title_;
}

QString Presenters::PlayerPresenter::getCurrentSongAuthor() const
{
    return s_author_;
}

QString Presenters::PlayerPresenter::getCurrentSongTextDuration() const
{
    return s_text_duration_;
}

QString Presenters::PlayerPresenter::getCurrentSongId() const
{
    return s_id_;
}

qint64 Presenters::PlayerPresenter::getCurrentSongDuration() const
{
    return s_duration_;
}

qint64 Presenters::PlayerPresenter::getCurrentSongPosition() const
{
    return s_position_;
}

qreal Presenters::PlayerPresenter::progress() const
{
    return s_duration_ > 0 ? qreal(s_position_) / qreal(s_duration_) : 0.0;
}

bool Presenters::PlayerPresenter::isPlaying() const
{
    return s_playing_;
}

bool Presenters::PlayerPresenter::isRadio() const
{
    return s_is_radio_;
}

QString Presenters::PlayerPresenter::getErrorMsg() const
{
    return error_;
}

// -------------------------
//
//      states loader
//
// -------------------------

void Presenters::PlayerPresenter::loadCurrentSongsStates()
{
    const std::optional<Song::SongItem> song = player_service_->getCurrentSong();

    if (song.has_value()) {
        s_title_ = song->getTitle();
        s_author_ = song->getAuthor();
        s_id_ = song->getId();
        s_text_duration_ = song->getTextDuration();
        s_duration_ = song->getDuration();
    } else {
        s_title_.clear();
        s_author_.clear();
        s_id_.clear();
        s_duration_ = 0;
        s_text_duration_.clear();
    }

    s_is_radio_ = player_service_->isRadioStream();

    if (!error_.isEmpty()) {
        error_.clear();
        emit error();
    }
}

// -------------------------
//
//  QML invocable actions
//
// -------------------------

void Presenters::PlayerPresenter::play()
{
    player_service_->play();
}

void Presenters::PlayerPresenter::pause()
{
    player_service_->pause();
}

void Presenters::PlayerPresenter::stop()
{
    player_service_->stop();
}

void Presenters::PlayerPresenter::next()
{
    player_service_->nextSong();
}

void Presenters::PlayerPresenter::previous()
{
    player_service_->previousSong();
}

void Presenters::PlayerPresenter::seek(qint64 pos)
{
    if (pos < 0) pos = 0;
    if (s_duration_ > 0 && pos > s_duration_) pos = s_duration_;
    player_service_->setPosition(quint64(pos));
}

void Presenters::PlayerPresenter::togglePlay()
{
    if (s_playing_) pause(); else play();
}

void Presenters::PlayerPresenter::like()
{
    player_service_->likeSong();
}

void Presenters::PlayerPresenter::download()
{
    player_service_->downloadSong();
}

void Presenters::PlayerPresenter::removeFromLiked()
{
    player_service_->removeSongFromLiked();
}

void Presenters::PlayerPresenter::removeFromDownloaded()
{
    player_service_->removeSongFromDownloaded();
}

// -------------------------
//
//          slots
//
// -------------------------

void Presenters::PlayerPresenter::onTrackChanged()
{
    loadCurrentSongsStates();
    s_position_ = 0;
    emit currentTrackChanged();
    emit positionChanged();
}

void Presenters::PlayerPresenter::onPositionChanged(qint64 pos)
{
    s_position_ = pos;
    emit positionChanged();
}

void Presenters::PlayerPresenter::onStateChanged(bool playing)
{
    s_playing_ = playing;
    emit playingChanged();
}

void Presenters::PlayerPresenter::onError(const QString& msg)
{
    error_ = msg;
    emit error();
}

void Presenters::PlayerPresenter::onTrackFinished()
{}