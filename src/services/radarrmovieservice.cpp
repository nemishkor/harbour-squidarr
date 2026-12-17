#include "radarrmovieservice.h"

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
    model->clear();
    api.getMovies();
    return model;
}

RequestInfo *RadArrMovieService::getRequest() const
{
    return request;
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
    QJsonArray movies = QJsonDocument::fromJson(data).array();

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
    qDebug() << "RadArrMovieService: get list using API - done";
}

void RadArrMovieService::posterCached(const QString &sourceUrl, const QString &localUrl)
{
    model->updatePosterUrl(sourceUrl, localUrl);
}
