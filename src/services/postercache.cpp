#include "postercache.h"

#include <QCryptographicHash>
#include <QFileInfo>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QUrl>
#include <QUrlQuery>

PosterCache::PosterCache(Api &api, QObject *parent) :
    QObject(parent),
    api(api),
    storage(new CacheStorage(QStringLiteral("posters"), this))
{
}

QString PosterCache::cacheKey(const QString &sourceUrl) const
{
    QUrl url(sourceUrl);
    QUrlQuery query(url);
    query.removeAllQueryItems("apikey");
    url.setQuery(query);
    return url.toString(QUrl::FullyEncoded);
}

QString PosterCache::cacheFileName(const QString &sourceUrl) const
{
    const QString key = cacheKey(sourceUrl);
    const QByteArray hash = QCryptographicHash::hash(key.toUtf8(), QCryptographicHash::Md5).toHex();
    const QString suffix = QFileInfo(QUrl(sourceUrl).path()).suffix().toLower();
    const QString extension = QRegularExpression(QStringLiteral("^[a-z0-9]{1,8}$")).match(suffix).hasMatch()
            ? suffix : QStringLiteral("jpg");

    return QString::fromLatin1(hash) + QLatin1Char('.') + extension;
}

QString PosterCache::cachedFileUrl(const QString &sourceUrl) const
{
    if (sourceUrl.isEmpty())
        return QString();

    return storage->fileUrl(cacheFileName(sourceUrl));
}

void PosterCache::cache(const QString &sourceUrl)
{
    if (sourceUrl.isEmpty() || !cachedFileUrl(sourceUrl).isEmpty()) {
        qDebug() << "Skip poster caching. Source URL is empty or cached file exists already";
        return;
    }

    const QUrl url(sourceUrl);
    if (!url.isValid() || (url.scheme() != QLatin1String("http") && url.scheme() != QLatin1String("https"))) {
        qDebug() << "Skip poster caching. Invalid URL or scheme is unsupported:" << url.scheme();
        return;
    }

    const QString key = cacheKey(sourceUrl);
//    qDebug() << "Poster cache key:" << key;
    if (pendingSources.contains(key)) {
        pendingSources[key].append(sourceUrl);
        return;
    }

    const QString fileName = cacheFileName(sourceUrl);
//    qDebug() << "Poster cache file name:" << fileName;

    pendingSources.insert(key, QStringList() << sourceUrl);
    qDebug() << "Downloading" << url.toString();
    QNetworkReply *reply = networkManager.get(api.buildRequest(url));
    connect(reply, &QNetworkReply::finished, this, [this, reply, key, fileName]() {
        const QByteArray data = reply->readAll();
        const QVariant statusAttribute = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
        const int statusCode = statusAttribute.isValid() ? statusAttribute.toInt() : 200;
        bool saved = reply->error() == QNetworkReply::NoError && statusCode < 400 && !data.isEmpty();

        if (saved) {
            saved = storage->write(fileName, data);
            qDebug() << "File is saved";
        } else {
            qDebug() << "Failed to download poster" << statusCode << data;
        }

        const QStringList sources = pendingSources.take(key);
        const QString localUrl = saved ? storage->fileUrl(fileName) : QString();
        if (!localUrl.isEmpty()) {
            for (const QString &source : sources)
                emit cached(source, localUrl);
        }

        reply->deleteLater();
    });
}
