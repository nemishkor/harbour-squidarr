#include "settings.h"

Settings::Settings(QObject *parent) : QObject(parent)
{
    const QString settingsPath =
        QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation)
        + "/" + QCoreApplication::applicationName() + ".conf";
    settings = new QSettings(settingsPath, QSettings::NativeFormat);
    apiKey = settings->value("apiKey", "").toString();
    apiUrl = settings->value("apiUrl", "").toString();
}

const QString &Settings::getApiKey() const
{
    return apiKey;
}

void Settings::setApiKey(const QString &newApiKey)
{
    qInfo() << "Settings: set apiKey";
    if (apiKey == newApiKey)
        return;
    apiKey = newApiKey;
    settings->setValue("apiKey", apiKey);
    emit apiKeyChanged();
}

const QString &Settings::getApiUrl() const
{
    return apiUrl;
}

void Settings::setApiUrl(const QString &newApiUrl)
{
    qInfo() << "Settings: set apiUrl";
    if (apiUrl == newApiUrl)
        return;
    apiUrl = newApiUrl;
    settings->setValue("apiUrl", apiUrl);
    emit apiUrlChanged();
}
