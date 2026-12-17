#ifndef SETTINGS_H
#define SETTINGS_H

#include <QDebug>
#include <QObject>
#include <QSettings>
#include <QCoreApplication>
#include <QStandardPaths>

class Settings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString apiKey READ getApiKey WRITE setApiKey NOTIFY apiKeyChanged)
    Q_PROPERTY(QString apiUrl READ getApiUrl WRITE setApiUrl NOTIFY apiUrlChanged)
    Q_PROPERTY(QString radarrMoviesViewMode READ getRadarrMoviesViewMode WRITE setRadarrMoviesViewMode NOTIFY radarrMoviesViewModeChanged)
    Q_PROPERTY(QString radarrMoviesSortBy READ getRadarrMoviesSortBy WRITE setRadarrMoviesSortBy NOTIFY radarrMoviesSortByChanged)

public:
    explicit Settings(QObject *parent = nullptr);

    const QString &getApiKey() const;
    void setApiKey(const QString &newApiKey);

    const QString &getApiUrl() const;
    void setApiUrl(const QString &newApiUrl);

    const QString &getRadarrMoviesViewMode() const;
    void setRadarrMoviesViewMode(const QString &newRadarrMoviesViewMode);

    const QString &getRadarrMoviesSortBy() const;
    void setRadarrMoviesSortBy(const QString &newRadarrMoviesSortBy);

private:
    QSettings *settings;
    QString apiUrl;
    QString apiKey;
    QString radarrMoviesViewMode;
    QString radarrMoviesSortBy;

signals:
    void apiKeyChanged();
    void apiUrlChanged();
    void radarrMoviesViewModeChanged();
    void radarrMoviesSortByChanged();
};

#endif // SETTINGS_H
