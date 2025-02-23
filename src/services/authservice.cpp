#include "authservice.h"

AuthService::AuthService(Api &api,
                         Settings &settings,
                         QObject *parent) :
    QObject(parent),
    api(api),
    settings(settings),
    request(api.getRequestInfo(Api::WorkerName::ApiInfo))
{
    connect(&api, &Api::loadApiInfoDone, this, &AuthService::recieveApiInfo);
}

void AuthService::useApiInfoModel(ApiInfoModel *model)
{
    this->model = model;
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

void AuthService::logout(ArrType *type)
{
    if (type->getType() == ArrType::RAD_ARR) {
        settings.setApiUrl(QString());
        settings.setApiKey(QString());
        qDebug() << "logout from radArr";
    }
}

RequestInfo *AuthService::getRequest() const
{
    return request;
}

void AuthService::recieveApiInfo(QByteArray &data)
{
    QJsonObject obj = QJsonDocument::fromJson(data).object();
    model->setVersion(obj["current"].toString());
}
