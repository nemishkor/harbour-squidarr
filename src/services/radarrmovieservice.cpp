#include "radarrmovieservice.h"

#include <QJsonParseError>

namespace {
const QString moviesCacheKey = QStringLiteral("movies.json");
}

RadArrMovieService::RadArrMovieService(Api &api, Settings &settings, QObject *parent) :
    QObject(parent),
    api(api),
    settings(settings),
    model(new RadArrMoviesListModel(this)),
    request(api.getRequestInfo(Api::WorkerName::GetMovies)),
    posterCache(new PosterCache(api, this)),
    cache(new CacheStorage(QStringLiteral("radarr"), this))
{
    connect(&api, &Api::getMoviesDone, this, &RadArrMovieService::moviesAreLoaded);
    connect(posterCache, &PosterCache::cached, this, &RadArrMovieService::posterCached);
    connect(request, &RequestInfo::stateChanged, this, &RadArrMovieService::requestStateChanged);
    connect(&settings, &Settings::radarrMoviesSortByChanged, this, &RadArrMovieService::sortByChanged);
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
    const QJsonArray cachedMovies = cache->readArray(moviesCacheKey);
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
    const QJsonArray cachedMoviesArray = cache->readArray(moviesCacheKey);
    const QByteArray serializedMovies = QJsonDocument(movies).toJson(QJsonDocument::Compact);
    const QByteArray cachedMovies = QJsonDocument(cachedMoviesArray).toJson(QJsonDocument::Compact);
    if (!cachedMoviesArray.isEmpty() && serializedMovies == cachedMovies) {
        qDebug() << "RadArrMovieService: API list matches cache";
        emit moviesAreUpToDate();
        return;
    }

    cache->write(moviesCacheKey, movies);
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
    model->sortBy(settings.getRadarrMoviesSortBy());
    emit hasMoviesChanged();
}

void RadArrMovieService::sortByChanged()
{
    model->sortBy(settings.getRadarrMoviesSortBy());
}

void RadArrMovieService::posterCached(const QString &sourceUrl, const QString &localUrl)
{
    model->updatePosterUrl(sourceUrl, localUrl);
}

void RadArrMovieService::requestStateChanged()
{
    if (request->getState() != RequestInfo::Failed)
        return;

    QString error = request->getError();
    if (error.isEmpty())
        error = QStringLiteral("Opps. Something went wrong. Failed request to the server");

    qWarning() << "RadArrMovieService: get list using API - failed:" << error;
    emit moviesLoadFailed(error);
}
