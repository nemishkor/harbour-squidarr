#include "radarrindexerservice.h"

RadArrIndexerService::RadArrIndexerService(
        Api &api,
        QObject *parent) :
    QObject(parent),
    api(api),
    model(new RadArrIndexesListModel(this)),
    request(api.getRequestInfo(Api::WorkerName::GetIndexers)),
    indexer(new RadArrIndexer(this)),
    indexerRequest(api.getRequestInfo(Api::WorkerName::GetIndexer))
{
    connect(&api, &Api::getIndexersDone, this, &RadArrIndexerService::indexersAreLoaded);
    connect(&api, &Api::getIndexerDone, this, &RadArrIndexerService::indexerIsLoaded);
}

RequestInfo *RadArrIndexerService::getRequest() const
{
    return request;
}

RadArrIndexesListModel *RadArrIndexerService::getModel() const
{
    api.getIndexers();
    return model;
}

RadArrIndexer *RadArrIndexerService::getIndexer() const
{
    return indexer;
}

RequestInfo *RadArrIndexerService::getIndexerRequest() const
{
    return indexerRequest;
}

void RadArrIndexerService::loadIndexer(int id)
{
    qDebug() << "loadIndexer in service" << id;
    api.getIndexer(id);
}

void RadArrIndexerService::indexersAreLoaded(QByteArray &data)
{
    qDebug() << "RadArrIndexerService: get list using API - got data";
    model->add(QJsonDocument::fromJson(data));
    qDebug() << "RadArrIndexerService: get list using API - done";
}

void RadArrIndexerService::indexerIsLoaded(QByteArray &data)
{
    qDebug() << "RadArrIndexerService: get item using API - got data";
    indexer->fill(QJsonDocument::fromJson(data).object());
    qDebug() << "RadArrIndexerService: get item using API - done";
}
