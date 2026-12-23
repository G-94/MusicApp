#include "tracklistpresenter.h"

Presenters::TracklistPresenter::TracklistPresenter(QObject *parent) :
    QObject{parent}
{}

// -------------------------
//
//          getters
//
// -------------------------

QString Presenters::TracklistPresenter::getTitle() const
{
    return title_;
}

QVariantList Presenters::TracklistPresenter::getTracks() const
{
    return tracks_;
}

bool Presenters::TracklistPresenter::isLoading() const
{
    return loading_;
}

QString Presenters::TracklistPresenter::getError() const
{
    return error_;
}

// -------------------------
//
// setters && used by loaders
//
// -------------------------

void Presenters::TracklistPresenter::setTitle(const QString &title)
{
    if (title_ == title) return;
    title_ = title;
    emit titleChanged();
}

void Presenters::TracklistPresenter::setTracks(const QVector<Song::SongItem> &tracklist)
{
    tracks_.clear();
    for (const Song::SongItem& song : tracklist) {
        QVariantMap ui_item;

        ui_item["id"] = song.getId();
        ui_item["title"] = song.getTitle();
        ui_item["author"] = song.getAuthor();
        ui_item["duration"] = song.getDuration();
        ui_item["textDuration"] = song.getTextDuration();
        tracks_.append(ui_item);
    }
    emit tracksChanged();
}

void Presenters::TracklistPresenter::setLoading(bool state)
{
    if (loading_ == state) return;
    loading_ = state;
    emit loadingChanged();
}

void Presenters::TracklistPresenter::setError(const QString &err)
{
    if (error_ == err) return;
    error_ = err;
    emit error();
}

void Presenters::TracklistPresenter::clear()
{
    title_.clear();
    tracks_.clear();
    loading_ = false;
    error_.clear();
    emit titleChanged();
    emit tracksChanged();
    emit loadingChanged();
    emit error();
}