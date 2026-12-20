/*

-------------------------------------------------------------------------

    Search presenter is a layer between qml and search service
        used to react on user actions in ui

-------------------------------------------------------------------------

*/

#ifndef SEARCHPRESENTER_H
#define SEARCHPRESENTER_H

#include <QObject>
#include <QString>
#include <QVariantList>
#include <memory>
#include <QVector>
#include <QtQml/qqmlregistration.h>

#include "searchservice.h"
#include "artistitem.h"
#include "albumitem.h"
#include "songitem.h"

namespace Presenters {

class SearchPresenter final : public QObject
{
    Q_OBJECT
    // QML_ELEMENT

private:

    // QML properties that can be read

    Q_PROPERTY(QString      query       READ getQuery        NOTIFY queryChanged)
    Q_PROPERTY(QVariantList artists     READ getArtists      NOTIFY artistsChanged)
    Q_PROPERTY(QVariantList albums      READ getAlbums       NOTIFY albumsChanged)
    Q_PROPERTY(QVariantList tracks      READ getTracks       NOTIFY tracksChanged)
    Q_PROPERTY(int          currentPage READ getCurrentPage  NOTIFY currentPageChanged)
    Q_PROPERTY(int          totalPages  READ getTotalPages   NOTIFY totalPagesChanged)
    Q_PROPERTY(bool         hasMore     READ isHasMore       NOTIFY hasMoreChanged)
    Q_PROPERTY(bool         isLoading   READ isLoading       NOTIFY loadingChanged)
    Q_PROPERTY(QString      errorMsg    READ getError        NOTIFY error)

public:
    explicit SearchPresenter(Service::SearchService* search_service, QObject *parent = nullptr);

public:

    // getters

    QString getQuery() const;

    int getTotalPages() const;
    int getCurrentPage() const;

    QVariantList getArtists() const;
    QVariantList getAlbums() const;
    QVariantList getTracks() const;
    bool isHasMore() const;
    bool isLoading() const;
    QString getError() const;

public:

    // QML invocable actions

    Q_INVOKABLE void search(const QString& query);
    Q_INVOKABLE void nextPage();
    Q_INVOKABLE void prevPage();
    Q_INVOKABLE void reset();

private:

    // local state setters

    void setLoading(bool value);
    void setError(const QString& msg);

private:

    // get tracklist for current page
    void buildTracklistForCurrentPage();

private:

    Service::SearchService* search_service_;

    // search states and results

    QString query_;

    std::shared_ptr<QVector<Song::SongItem>> all_tracks_;

    int total_pages_ = 1;
    int current_page_ = 1;

    QVariantList artists_;
    QVariantList albums_;
    QVariantList tracks_;

    bool has_more_ = false;
    bool is_loading_ = false;
    QString error_;

private:

    // consts on pages data

    static constexpr int kMaxArtistsOnPage = 4;
    static constexpr int kMaxAlbumsOnPage = 4;
    static constexpr int kTracksPerPage = 48;

private slots:

    // search service signals wrapper

    void onArtistsFound(std::shared_ptr<QVector<Artists::ArtistItem>> result);
    void onAlbumsFound(std::shared_ptr<QVector<Album::AlbumItem>> result);
    void onSongsOnePageFound(std::shared_ptr<QVector<Song::SongItem>> result);
    void onSongsFound(std::shared_ptr<QVector<Song::SongItem>> result);
    void onError(const QString& msg);

signals:

    void queryChanged();
    void artistsChanged();
    void albumsChanged();
    void tracksChanged();
    void currentPageChanged();
    void totalPagesChanged();
    void hasMoreChanged();
    void loadingChanged();
    void error();

};

}

#endif // SEARCHPRESENTER_H