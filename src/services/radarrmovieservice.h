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

public:
    RadArrMovieService(Api &api, Settings &settings, QObject *parent);

    RadArrMoviesListModel *getModel() const;
    RequestInfo *getRequest() const;

private:
    Api &api;
    Settings &settings;
    RadArrMoviesListModel *model;
    RequestInfo *request;
    PosterCache *posterCache;

    QString buildCoverUrl(const QString &url) const;

public slots:
    void moviesAreLoaded(QByteArray &data);
    void posterCached(const QString &sourceUrl, const QString &localUrl);
};

#endif // RADARRMOVIESERVICE_H