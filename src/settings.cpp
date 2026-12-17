#include "settings.h"

#include <QStringList>

namespace {
const QStringList radarrMoviesSortFields = QStringList()
        << "added" << "ratings.imdb" << "year" << "releaseDate" << "status";
}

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
    radarrMoviesSortBy = settings->value("radarrMoviesSortBy", "added").toString();
    if (!radarrMoviesSortFields.contains(radarrMoviesSortBy)) {
        radarrMoviesSortBy = "added";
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

const QString &Settings::getRadarrMoviesSortBy() const
{
    return radarrMoviesSortBy;
}

void Settings::setRadarrMoviesSortBy(const QString &newRadarrMoviesSortBy)
{
    if (radarrMoviesSortBy == newRadarrMoviesSortBy || !radarrMoviesSortFields.contains(newRadarrMoviesSortBy))
        return;
    radarrMoviesSortBy = newRadarrMoviesSortBy;
    settings->setValue("radarrMoviesSortBy", radarrMoviesSortBy);
    emit radarrMoviesSortByChanged();
}
