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

    QString buildCoverUrl(const QString &url) const;
    QString cacheFilePath() const;
    QJsonArray readCache() const;
    void writeCache(const QJsonArray &movies) const;
    void applyMovies(QJsonArray movies);

signals:
    void hasMoviesChanged();

public slots:
    void moviesAreLoaded(QByteArray &data);
    void posterCached(const QString &sourceUrl, const QString &localUrl);
};

#endif // RADARRMOVIESERVICE_H