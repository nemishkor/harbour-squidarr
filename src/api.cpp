#include "api.h"

Api::Api(Settings &settings, QObject *parent) :
    QObject(parent),
    settings(settings)
{
    setBaseUrl(settings.getApiUrl());
    apiKey = settings.getApiKey();

    setupWorker(ApiInfo, SIGNAL(loadApiInfoDone(QByteArray &)));
    setupWorker(GetIndexers, SIGNAL(getIndexersDone(QByteArray &)));
    setupWorker(GetIndexer, SIGNAL(getIndexerDone(QByteArray &)));
    setupWorker(GetMovies, SIGNAL(getMoviesDone(QByteArray &)));
}

RequestInfo *Api::getRequestInfo(WorkerName name)
{
    return workers[name]->getRequestInfo();
}

void Api::getApiInfo(const QString &url, const QString &key)
{
    qDebug() << "Api:" << ApiInfo << "GET" << "request to" << url + "/api/";
    getWorker(ApiInfo)->get(buildRequest(QUrl(url + "/api/"), key));
}

void Api::getIndexers()
{
    getResource(GetIndexers, "indexer");
}

void Api::getIndexer(int id)
{
    getResource(GetIndexer, QString("indexer/").append(QString::number(id)));
}

void Api::getMovies()
{
    getResource(GetMovies, "movie");
}

void Api::getResource(WorkerName workerName, const Form &form)
{
    QString endpoint;
    QUrlQuery query;
    bool ok = true;

    getEndpointAndQuery(workerName, endpoint, query, &ok);

    if (!ok) {
        qWarning() << "request is not Ok to send";
        return;
    }

    form.populateQuery(query);

    getResource(workerName, endpoint, query);
}

QUrl Api::buildUrl(const QString &url, const QUrlQuery &query)
{
    QUrl urlObj = buildUrl(url);
    urlObj.setQuery(query);
    return urlObj;
}

QUrl Api::buildUrl(const QString &url)
{
    if (url.startsWith("/")) {
        QString newUrl = url;
        return QUrl(baseUrl + newUrl.remove(0, 1));
    }
    return QUrl(baseUrl + url);
}

QNetworkRequest Api::buildRequest(const QUrl &url)
{
    QNetworkRequest request(url);
    request.setRawHeader(QByteArray("X-Api-Key"), QString(apiKey).toUtf8());
    request.setRawHeader(QByteArray("accept"), QByteArray("application/json"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    return request;
}

QNetworkRequest Api::buildRequest(const QUrl &url, const QString &apiKey)
{
    QNetworkRequest request(url);
    request.setRawHeader(QByteArray("X-Api-Key"), QString(apiKey).toUtf8());
    request.setRawHeader(QByteArray("accept"), QByteArray("application/json"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    return request;
}

QNetworkRequest Api::buildRequest(const QString &endpoint)
{
    return buildRequest(buildUrl(endpoint));
}

QNetworkRequest Api::buildRequest(const QString &endpoint, const QUrlQuery &query)
{
    return buildRequest(buildUrl(endpoint, query));
}

void Api::setApiKey(const QString &newApiKey)
{
    apiKey = newApiKey;
}

void Api::setBaseUrl(const QString &newBaseUrl)
{
    baseUrl = newBaseUrl + "/api/v3/";
}

void Api::setupWorker(WorkerName name, const char *method)
{
    ApiWorker* worker = new ApiWorker(&networkManager, this);
    workers.insert(name, worker);
    connect(worker, SIGNAL(done(QByteArray &)), this, method);
}

ApiWorker *Api::getWorker(WorkerName name) const
{
    return workers[name];
}

void Api::getEndpointAndQuery(WorkerName workerName, QString &endpoint, QUrlQuery &query, bool *ok)
{
    switch (workerName) {
    default:
        qWarning() << "API: Invalid worker name was passed to the getResource method:" << workerName;
        *ok = false;
        return;
    }
}

void Api::getResource(WorkerName workerName, const QString &endpoint)
{
    log(workerName, "GET", endpoint);
    getWorker(workerName)->get(buildRequest(endpoint));
}

void Api::getResource(WorkerName workerName, const QString &endpoint, const QUrlQuery &query)
{
    log(workerName, "GET", endpoint, query);
    getWorker(workerName)->get(buildRequest(endpoint, query));
}

void Api::postResource(WorkerName workerName, const QString &endpoint, const QByteArray &data)
{
    log(workerName, "POST", endpoint);
    getWorker(workerName)->post(buildRequest(endpoint), data);
}

void Api::postResource(WorkerName workerName, const QString &endpoint, const QUrlQuery &query, const QJsonObject &data)
{
    log(workerName, "POST", endpoint, query);
    getWorker(workerName)->post(buildRequest(endpoint, query), QJsonDocument(data).toJson());
}

void Api::postResource(WorkerName workerName, const QString &endpoint, const QUrlQuery &query, const QByteArray &data)
{
    log(workerName, "POST", endpoint, query);
    getWorker(workerName)->post(buildRequest(endpoint, query), data);
}

void Api::deleteResource(WorkerName workerName, const QString &endpoint, const QUrlQuery &query)
{
    log(workerName, "DELETE", endpoint, query);
    getWorker(workerName)->deleteResource(buildRequest(endpoint, query));
}

void Api::log(WorkerName workerName, const QString &method, const QString &endpoint)
{
    qDebug() << "Api:" << workerName << method << "request to" << buildUrl(endpoint).toString();
}

void Api::log(WorkerName workerName, const QString &method, const QString &endpoint, const QUrlQuery &query)
{
    QUrlQuery filteredQuery;
    QList<QPair<QString, QString>> queryItems = query.queryItems();
    for (QList<QPair<QString, QString>>::const_iterator it = queryItems.constBegin(); it != queryItems.constEnd(); it++) {
        if (sensitiveQueryParams.contains(it->first)) {
            filteredQuery.addQueryItem(it->first, "***");
        } else {
            filteredQuery.addQueryItem(it->first, it->second);
        }
    }

    qDebug() << "Api:" << workerName << method << "request to" << buildUrl(endpoint, filteredQuery).toString();
}
