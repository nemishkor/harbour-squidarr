#ifndef RADARRINDEXERSERVICE_H
#define RADARRINDEXERSERVICE_H

#include <QObject>
#include <QJsonDocument>

#include "src/api.h"
#include "src/models/requestinfo.h"
#include "src/models/radarrindexeslistmodel.h"
#include "src/models/radarrindexer.h"

class RadArrIndexerService : public QObject
{
    Q_OBJECT
    Q_PROPERTY(RadArrIndexesListModel * model READ getModel CONSTANT)
    Q_PROPERTY(RequestInfo * request READ getRequest CONSTANT)
    Q_PROPERTY(RadArrIndexer * indexer READ getIndexer CONSTANT)

public:
    RadArrIndexerService(Api &api, QObject *parent);

    RadArrIndexesListModel *getModel() const;
    RequestInfo *getRequest() const;
    RadArrIndexer *getIndexer() const;
    RequestInfo *getIndexerRequest() const;
    Q_INVOKABLE void loadIndexer(int id);

private:
    // Deps begin
    Api &api;
    // Deps end

    RadArrIndexesListModel *model;
    RequestInfo *request;
    RadArrIndexer *indexer;
    RequestInfo *indexerRequest;

    Q_PROPERTY(RequestInfo * indexerRequest READ getIndexerRequest CONSTANT)

public slots:
    void indexersAreLoaded(QByteArray &data);
    void indexerIsLoaded(QByteArray &data);

signals:

};

#endif // RADARRINDEXERSERVICE_H
