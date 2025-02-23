#include "apiinfomodel.h"

ApiInfoModel::ApiInfoModel(QObject *parent) : QObject(parent)
{

}

const QString &ApiInfoModel::getUrl() const
{
    return url;
}

void ApiInfoModel::setUrl(const QString &newUrl)
{
    if (url == newUrl)
        return;
    url = newUrl;
    emit urlChanged();
}

const QString &ApiInfoModel::getKey() const
{
    return key;
}

void ApiInfoModel::setKey(const QString &newKey)
{
    if (key == newKey)
        return;
    key = newKey;
    emit keyChanged();
}

const QString &ApiInfoModel::getVersion() const
{
    return version;
}

void ApiInfoModel::setVersion(const QString &newVersion)
{
    if (version == newVersion)
        return;
    version = newVersion;
    emit versionChanged();
}

ArrType::Type ApiInfoModel::getType() const
{
    return type;
}

void ApiInfoModel::setType(ArrType::Type newType)
{
    if (type == newType)
        return;
    type = newType;
    emit typeChanged();
}
