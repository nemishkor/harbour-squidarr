#ifndef API_H
#define API_H

#include <QDebug>
#include <QJsonDocument>
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QUrlQuery>

#include "apiworker.h"
#include "src/settings.h"
#include "src/forms/form.h"
#include "src/forms/nullform.h"

class Api : public QObject
{
    Q_OBJECT
public:
    enum WorkerName {
        ApiInfo = 0,
        GetIndexers,
        GetIndexer,
        GetMovies,
    };

    explicit Api(Settings &settings, QObject *parent = nullptr);

    RequestInfo* getRequestInfo(WorkerName name);
    void setBaseUrl(const QString &newBaseUrl);
    void setApiKey(const QString &newApiKey);
    void getApiInfo(const QString &url, const QString &key);
    void getIndexers();
    void getIndexer(int id);
    void getMovies();

private:
    Settings &settings;
    QNetworkAccessManager networkManager;
    QUrl buildUrl(const QString &url, const QUrlQuery &query);
    QUrl buildUrl(const QString &url);
    QNetworkRequest buildRequest(const QUrl &url);
    QNetworkRequest buildRequest(const QUrl &url, const QString &apiKey);
    QNetworkRequest buildRequest(const QString &endpoint);
    QNetworkRequest buildRequest(const QString &endpoint, const QUrlQuery &query);
    QString baseUrl;
    QString apiKey;

    QMap<WorkerName, ApiWorker*> workers;
    void setupWorker(WorkerName name, const char *method);
    ApiWorker* getWorker(WorkerName name) const;

    void getEndpointAndQuery(WorkerName workerName, QString &endpoint, QUrlQuery &query, bool *ok);

    void getResource(WorkerName workerName, const QString &endpoint);
    void getResource(WorkerName workerName, const QString &endpoint, const QUrlQuery &query);
    void getResource(WorkerName workerName, const Form &form = NullForm());

    void postResource(WorkerName workerName, const QString &endpoint, const QByteArray &data);
    void postResource(WorkerName workerName, const QString &endpoint, const QUrlQuery &query, const QJsonObject &data);
    void postResource(WorkerName workerName, const QString &endpoint, const QUrlQuery &query, const QByteArray &data);

    void deleteResource(WorkerName workerName, const QString &endpoint, const QUrlQuery &query);

    void log(WorkerName workerName, const QString &method, const QString &endpoint);
    void log(WorkerName workerName, const QString &method, const QString &endpoint, const QUrlQuery &query);

    const QStringList sensitiveQueryParams;

signals:
    void loadApiInfoDone(QByteArray &);
    void getIndexersDone(QByteArray &);
    void getIndexerDone(QByteArray &);
    void getMoviesDone(QByteArray &);

};

#endif // API_H
