#include "librarypresenter.h"

Presenters::LibraryPresenter::LibraryPresenter(User_Data::UserDataManager *manager, QObject *parent) :
    QObject{parent}, manager_{manager}
{
    QObject::connect(manager_, &User_Data::UserDataManager::likedDownloadedSongsLoaded,
        this, &LibraryPresenter::updatePage);
}

// -------------------------
//
//          getters
//
// -------------------------

int Presenters::LibraryPresenter::getLikedCounter() const
{
    return manager_->getLikedTracklist().size();
}

int Presenters::LibraryPresenter::getDownloadedCounter() const
{
    return manager_->getDownloadedTracklist().size();
}

int Presenters::LibraryPresenter::getHistoryCounter() const
{
    return manager_->getHistoryTracklist().size();
}

QVariantList Presenters::LibraryPresenter::getTracks() const
{
    return tracks_;
}

Presenters::LibraryPresenter::Pages Presenters::LibraryPresenter::getCurrentPage() const
{
    return current_page_;
}

// -------------------------
//
//  QML invocable actions
//
// -------------------------

void Presenters::LibraryPresenter::openLiked()
{
    setPage(Pages::Liked);
}

void Presenters::LibraryPresenter::openDownloaded()
{
    setPage(Pages::Downloaded);
}

void Presenters::LibraryPresenter::openHistory()
{
    setPage(Pages::History);
}

void Presenters::LibraryPresenter::closePage()
{
    setPage(Pages::None);
}

void Presenters::LibraryPresenter::updatePage()
{
    tracks_ = buildTracks();
    emit tracksChanged();
    emit libraryChanged();
}

// -------------------------
//
// tracks builder && setters
//
// -------------------------

QVariantList Presenters::LibraryPresenter::buildTracks()
{
    const QVector<Song::SongItem>* source = getTracklistByPage(current_page_);
    if (not source)
        return {};

    QVariantList result;
    result.reserve(source->size());
    for (const Song::SongItem& song : *source) {
        QVariantMap item;

        item["id"] = song.getId();
        item["title"] = song.getTitle();
        item["author"] = song.getAuthor();
        item["duration"] = song.getDuration();
        item["textDuration"] = song.getTextDuration();
        result.append(item);
    }
    return result;
}

void Presenters::LibraryPresenter::setPage(Pages page)
{
    if (current_page_ != page) {
        current_page_ = page;
        emit currentPageChanged();
    }
    updatePage();
}

const QVector<Song::SongItem> *Presenters::LibraryPresenter::getTracklistByPage(Pages page) const
{
    switch (page) {
    case Pages::None:
        return nullptr;
    case Pages::Liked:
        return &manager_->getLikedTracklist();
    case Pages::Downloaded:
        return &manager_->getDownloadedTracklist();
    case Pages::History:
        return &manager_->getHistoryTracklist();
    default:
        return nullptr;
    }
}

