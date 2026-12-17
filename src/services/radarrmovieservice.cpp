#include "radarrmovieservice.h"

RadArrMovieService::RadArrMovieService(Api &api, Settings &settings, QObject *parent) :
    QObject(parent),
    api(api),
    settings(settings),
    model(new RadArrMoviesListModel(this)),
    request(api.getRequestInfo(Api::WorkerName::GetMovies))
{
    connect(&api, &Api::getMoviesDone, this, &RadArrMovieService::moviesAreLoaded);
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

QString RadArrMovieService::buildCoverUrl(const QString &url, bool addApiKey) const
{
    if (url.isEmpty())
        return QString();

    QUrl coverUrl(url);
    if (coverUrl.isRelative()) {
        QUrl baseUrl(settings.getApiUrl());
        QString basePath = baseUrl.path();
        QString coverPath = coverUrl.path();

        if (coverPath.startsWith("/")) {
            while (basePath.endsWith("/"))
                basePath.chop(1);
            baseUrl.setPath(basePath + coverPath);
            baseUrl.setQuery(coverUrl.query());
            coverUrl = baseUrl;
        } else {
            if (!basePath.endsWith("/"))
                basePath.append("/");
            baseUrl.setPath(basePath);
            coverUrl = baseUrl.resolved(coverUrl);
        }
    }

    if (addApiKey) {
        QUrlQuery query(coverUrl);
        query.removeAllQueryItems("apikey");
        query.addQueryItem("apikey", settings.getApiKey());
        coverUrl.setQuery(query);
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

        QString posterUrl = buildCoverUrl(images.getUrlByCoverType("poster"), true);
        QString remotePosterUrl = images.getRemoteUrlByCoverType("poster");
        if (remotePosterUrl.isEmpty())
            remotePosterUrl = movie["remotePoster"].toString();

        movie.insert("posterUrl", posterUrl);
        movie.insert("remotePosterUrl", buildCoverUrl(remotePosterUrl, false));
        movies.replace(i, movie);
    }

    model->clear();
    model->add(QJsonDocument(movies));
    qDebug() << "RadArrMovieService: get list using API - done";
}