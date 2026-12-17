#ifndef POSTERCACHE_H
#define POSTERCACHE_H

#include <QObject>
#include <QHash>
#include <QNetworkAccessManager>
#include <QStringList>

#include "src/api.h"
#include "src/services/cachestorage.h"

class PosterCache : public QObject
{
    Q_OBJECT

public:
    explicit PosterCache(Api &api, QObject *parent = nullptr);

    QString cachedFileUrl(const QString &sourceUrl) const;
    void cache(const QString &sourceUrl);

signals:
    void cached(const QString &sourceUrl, const QString &localUrl);

private:
    Api &api;
    CacheStorage *storage;
    QNetworkAccessManager networkManager;
    QHash<QString, QStringList> pendingSources;

    QString cacheKey(const QString &sourceUrl) const;
    QString cacheFileName(const QString &sourceUrl) const;
};

#endif // POSTERCACHE_H