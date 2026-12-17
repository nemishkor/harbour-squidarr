#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include <QObject>

#include "src/api.h"
#include "src/models/requestinfo.h"
#include "src/models/radarrindexer.h"

class EntityManager : public QObject
{
    Q_OBJECT
public:
    explicit EntityManager(Api &api, QObject *parent = nullptr) :
        QObject(parent),
        api(api)
    {
        connect(&api, &Api::getIndexerDone, this, &EntityManager::loadRadArrIndexerDone);
    }

    RequestInfo *load(RadArrIndexer *model)
    {
        radArrIndexerModel = model;
        api.getIndexer(model->getId());

        return api.getRequestInfo(Api::GetIndexer);
    }

signals:

private:
    // Deps begin
    Api &api;
    // Deps end

    RadArrIndexer *radArrIndexerModel;

private slots:
    void loadRadArrIndexerDone(QByteArray &data)
    {
        radArrIndexerModel->fill(QJsonDocument::fromJson(data).object());
    }
};

#endif // ENTITYMANAGER_H
