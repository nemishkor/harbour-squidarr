#include "settings.h"

Settings::Settings(QObject *parent) : QObject(parent)
{
    const QString settingsPath =
        QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation)
        + "/" + QCoreApplication::applicationName() + ".conf";
    settings = new QSettings(settingsPath, QSettings::NativeFormat);
    apiKey = settings->value("radArrApiKey", "").toString();
    apiUrl = settings->value("radArrApiUrl", "").toString();
    radarrMoviesViewMode = settings->value("radarrMoviesViewMode", "grid").toString();
    if (radarrMoviesViewMode != "grid" && radarrMoviesViewMode != "list") {
        radarrMoviesViewMode = "grid";
    }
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
    settings->setValue("radArrApiKey", apiKey);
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
    settings->setValue("radArrApiUrl", apiUrl);
    emit apiUrlChanged();
}

const QString &Settings::getRadarrMoviesViewMode() const
{
    return radarrMoviesViewMode;
}

void Settings::setRadarrMoviesViewMode(const QString &newRadarrMoviesViewMode)
{
    if (radarrMoviesViewMode == newRadarrMoviesViewMode)
        return;
    radarrMoviesViewMode = newRadarrMoviesViewMode;
    settings->setValue("radarrMoviesViewMode", radarrMoviesViewMode);
    emit radarrMoviesViewModeChanged();
}
