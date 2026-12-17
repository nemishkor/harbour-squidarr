#ifndef RADARRMOVIESERVICE_H
#define RADARRMOVIESERVICE_H

#include <QObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>
#include <QUrlQuery>

#include "src/api.h"
#include "src/settings.h"
#include "src/models/requestinfo.h"
#include "src/models/radarrmovieslistmodel.h"
#include "src/services/cachestorage.h"
#include "src/services/postercache.h"

class RadArrMovieService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(RadArrMoviesListModel * model READ getModel CONSTANT)
    Q_PROPERTY(RequestInfo * request READ getRequest CONSTANT)
    Q_PROPERTY(bool hasMovies READ hasMovies NOTIFY hasMoviesChanged)

public:
    RadArrMovieService(Api &api, Settings &settings, QObject *parent);

    RadArrMoviesListModel *getModel() const;
    RequestInfo *getRequest() const;
    bool hasMovies() const;

    Q_INVOKABLE void load();
    Q_INVOKABLE void refresh();

private:
    Api &api;
    Settings &settings;
    RadArrMoviesListModel *model;
    RequestInfo *request;
    PosterCache *posterCache;
    CacheStorage *cache;

    QString buildCoverUrl(const QString &url) const;
    void applyMovies(QJsonArray movies);

signals:
    void hasMoviesChanged();
    void moviesAreUpToDate();
    void moviesLoadFailed(const QString &error);

public slots:
    void moviesAreLoaded(QByteArray &data);
    void sortByChanged();
    void posterCached(const QString &sourceUrl, const QString &localUrl);
    void requestStateChanged();
};

#endif // RADARRMOVIESERVICE_H