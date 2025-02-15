#include "authservice.h"

AuthService::AuthService(Api &api,
                         Settings &settings,
                         QObject *parent) :
    QObject(parent),
    api(api),
    settings(settings),
    request(api.getRequestInfo(Api::WorkerName::ApiInfo)),
    model(new ApiInfoModel(this))
{
    connect(&api, &Api::loadApiInfoDone, this, &AuthService::recieveApiInfo);

    model->setUrl(settings.getApiUrl());
    model->setKey(settings.getApiKey());
}

void AuthService::test()
{
    if (!model->getUrl().isEmpty() && !model->getKey().isEmpty()) {
        api.getApiInfo(model->getUrl(), model->getKey());
    }
}

void AuthService::save()
{
    settings.setApiUrl(model->getUrl());
    settings.setApiKey(model->getKey());
    api.setBaseUrl(model->getUrl());
    api.setApiKey(model->getKey());
    model->setKey(QString());
    model->setUrl(QString());
    model->setVersion(QString());
}

RequestInfo *AuthService::getRequest() const
{
    return request;
}

ApiInfoModel *AuthService::getModel() const
{
    return model;
}

void AuthService::recieveApiInfo(QByteArray &data)
{
    QJsonObject obj = QJsonDocument::fromJson(data).object();
    model->setVersion(obj["current"].toString());
}
