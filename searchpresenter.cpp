#include "searchpresenter.h"

Presenters::SearchPresenter::SearchPresenter(Service::SearchService *search_service, QObject *parent) :
    QObject{parent}, search_service_{search_service}
{
    connect(search_service_, &Service::SearchService::artistsFind, this, &SearchPresenter::onArtistsFound);
    connect(search_service_, &Service::SearchService::albumsFind, this, &SearchPresenter::onAlbumsFound);
    connect(search_service_, &Service::SearchService::songsOnePageFind, this, &SearchPresenter::onSongsOnePageFound);
    connect(search_service_, &Service::SearchService::songsFind, this, &SearchPresenter::onSongsFound);
    connect(search_service_, &Service::SearchService::error, this, &SearchPresenter::onError);
}

// -------------------------
//
//          getters
//
// -------------------------

QString Presenters::SearchPresenter::getQuery() const
{
    return query_;
}

int Presenters::SearchPresenter::getCurrentPage() const
{
    return current_page_;
}

int Presenters::SearchPresenter::getTotalPages() const
{
    return total_pages_;
}

QVariantList Presenters::SearchPresenter::getArtists() const
{
    return artists_;
}

QVariantList Presenters::SearchPresenter::getAlbums() const
{
    return albums_;
}

QVariantList Presenters::SearchPresenter::getTracks() const
{
    return tracks_;
}

bool Presenters::SearchPresenter::isHasMore() const
{
    return has_more_;
}

bool Presenters::SearchPresenter::isLoading() const
{
    return is_loading_;
}

QString Presenters::SearchPresenter::getError() const
{
    return error_;
}

// -------------------------
//
//   QML inocable actions
//
// -------------------------

void Presenters::SearchPresenter::search(const QString &query)
{
    if (query.trimmed().isEmpty()) {
        reset();
        return;
    }

    query_ = query;
    emit queryChanged();

    artists_.clear();
    albums_.clear();
    tracks_.clear();

    emit artistsChanged();
    emit albumsChanged();
    emit tracksChanged();

    has_more_ = false;
    emit hasMoreChanged();

    setLoading(true);
    setError("");

    search_service_->search(query);
}

void Presenters::SearchPresenter::nextPage()
{
    if (not has_more_ or is_loading_) return;
    ++current_page_;
    emit currentPageChanged();
}

void Presenters::SearchPresenter::prevPage()
{
    if (current_page_ == 1 or is_loading_) return;
    --current_page_;
    emit currentPageChanged();
}

void Presenters::SearchPresenter::reset()
{
    query_.clear();
    artists_.clear();
    albums_.clear();
    tracks_.clear();
    current_page_ = 1;
    has_more_ = false;
    is_loading_ = false;
    error_.clear();

    emit queryChanged();
    emit artistsChanged();
    emit albumsChanged();
    emit tracksChanged();
    emit currentPageChanged();
    emit hasMoreChanged();
}

// -------------------------
//
//   local states setters
//
// -------------------------

void Presenters::SearchPresenter::setLoading(bool value)
{
    is_loading_ = value;
    emit loadingChanged();
}

void Presenters::SearchPresenter::setError(const QString &msg)
{
    error_ = msg;
    if (not msg.isEmpty())
        emit error();
}

// -------------------------
//
//          slots
//
// -------------------------

void Presenters::SearchPresenter::onArtistsFound(std::shared_ptr<QVector<Artists::ArtistItem>> result)
{
    artists_.clear();

    int counter = 0;
    for (const Artists::ArtistItem& item : *result) {
        if (counter++ >= kMaxArtistsOnPage) break;

        QVariantMap ui_item;
        ui_item["id"] = item.getId();
        ui_item["name"] = item.getName();
        artists_.append(ui_item);
    }

    emit artistsChanged();
}

void Presenters::SearchPresenter::onAlbumsFound(std::shared_ptr<QVector<Album::AlbumItem>> result)
{
    albums_.clear();

    int counter = 0;
    for (const Album::AlbumItem& item : *result) {
        if (counter++ >= kMaxAlbumsOnPage) break;

        QVariantMap ui_item;
        ui_item["id"] = item.getId();
        ui_item["title"] = item.getTitle();
        ui_item["year"] = item.getYear();
        albums_.append(ui_item);
    }

    emit albumsChanged();
}

void Presenters::SearchPresenter::onSongsOnePageFound(std::shared_ptr<QVector<Song::SongItem>> result)
{

}

void Presenters::SearchPresenter::onSongsFound(std::shared_ptr<QVector<Song::SongItem>> result)
{

}

void Presenters::SearchPresenter::onError(const QString &msg)
{

}

