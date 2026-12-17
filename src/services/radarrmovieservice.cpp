#include "radarrmovieservice.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>

RadArrMovieService::RadArrMovieService(Api &api, Settings &settings, QObject *parent) :
    QObject(parent),
    api(api),
    settings(settings),
    model(new RadArrMoviesListModel(this)),
    request(api.getRequestInfo(Api::WorkerName::GetMovies)),
    posterCache(new PosterCache(api, this))
{
    connect(&api, &Api::getMoviesDone, this, &RadArrMovieService::moviesAreLoaded);
    connect(posterCache, &PosterCache::cached, this, &RadArrMovieService::posterCached);
}

RadArrMoviesListModel *RadArrMovieService::getModel() const
{
    return model;
}

RequestInfo *RadArrMovieService::getRequest() const
{
    return request;
}

bool RadArrMovieService::hasMovies() const
{
    return model->rowCount() > 0;
}

void RadArrMovieService::load()
{
    const QJsonArray cachedMovies = readCache();
    if (!cachedMovies.isEmpty())
        applyMovies(cachedMovies);

    api.getMovies();
}

void RadArrMovieService::refresh()
{
    api.getMovies();
}

QString RadArrMovieService::buildCoverUrl(const QString &url) const
{
    if (url.isEmpty())
        return QString();

    QUrl coverUrl(url);
    if (coverUrl.isRelative()) {
        return api.buildUrl(url).toString();
    }

    return coverUrl.toString();
}

QString RadArrMovieService::cacheFilePath() const
{
    const QString appDataLocation = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (appDataLocation.isEmpty())
        return QString();

    return appDataLocation + QStringLiteral("/radarr/movies.json");
}

QJsonArray RadArrMovieService::readCache() const
{
    const QString path = cacheFilePath();
    if (path.isEmpty())
        return QJsonArray();

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return QJsonArray();

    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &error);
    if (error.error != QJsonParseError::NoError || !document.isArray())
        return QJsonArray();

    qDebug() << "Hit movies cache";

    return document.array();
}

void RadArrMovieService::writeCache(const QJsonArray &movies) const
{
    const QString path = cacheFilePath();
    if (path.isEmpty())
        return;

    const QFileInfo fileInfo(path);
    if (!QDir().mkpath(fileInfo.path()))
        return;

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return;

    const QByteArray data = QJsonDocument(movies).toJson(QJsonDocument::Compact);
    if (file.write(data) == data.size())
        file.commit();
}

void RadArrMovieService::moviesAreLoaded(QByteArray &data)
{
    qDebug() << "RadArrMovieService: get list using API - got data";
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError || !document.isArray()) {
        qWarning() << "RadArrMovieService: API returned an invalid movie list";
        return;
    }

    const QJsonArray movies = document.array();
    const QByteArray serializedMovies = QJsonDocument(movies).toJson(QJsonDocument::Compact);
    const QByteArray cachedMovies = QJsonDocument(readCache()).toJson(QJsonDocument::Compact);
    if (serializedMovies == cachedMovies) {
        qDebug() << "RadArrMovieService: API list matches cache";
        return;
    }

    writeCache(movies);
    applyMovies(movies);
    qDebug() << "RadArrMovieService: get list using API - done";
}

void RadArrMovieService::applyMovies(QJsonArray movies)
{
    for (int i = 0; i < movies.size(); i++) {
        QJsonObject movie = movies[i].toObject();
        RadArrMovieImages images;
        images.add(movie["images"].toArray());

        QString posterUrl = buildCoverUrl(images.getUrlByCoverType("poster"));
        QString remotePosterUrl = images.getRemoteUrlByCoverType("poster");
        if (remotePosterUrl.isEmpty())
            remotePosterUrl = movie["remotePoster"].toString();

//        qDebug() << "posterUrl" << posterUrl;

        const QString cachedPosterUrl = posterCache->cachedFileUrl(posterUrl);

//        qDebug() << "cachedPosterUrl" << cachedPosterUrl;
        if (!cachedPosterUrl.isEmpty()) {
            posterUrl = cachedPosterUrl;
            qDebug() << "Cache hit" << posterUrl;
        } else
            posterCache->cache(posterUrl);

        movie.insert("posterUrl", posterUrl);
        movie.insert("remotePosterUrl", buildCoverUrl(remotePosterUrl));
//        qDebug() << "remotePosterUrl" << movie["remotePosterUrl"].toString();
        movies.replace(i, movie);
    }

    model->clear();
    model->add(QJsonDocument(movies));
    emit hasMoviesChanged();
}

void RadArrMovieService::posterCached(const QString &sourceUrl, const QString &localUrl)
{
    model->updatePosterUrl(sourceUrl, localUrl);
}
