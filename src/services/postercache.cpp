#include "postercache.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFileInfo>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUrl>
#include <QUrlQuery>

PosterCache::PosterCache(Api &api, QObject *parent) : QObject(parent), api(api)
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

QString PosterCache::cacheFilePath(const QString &sourceUrl) const
{
    const QString key = cacheKey(sourceUrl);
    const QByteArray hash = QCryptographicHash::hash(key.toUtf8(), QCryptographicHash::Md5).toHex();
    const QString suffix = QFileInfo(QUrl(sourceUrl).path()).suffix().toLower();
    const QString extension = QRegularExpression(QStringLiteral("^[a-z0-9]{1,8}$")).match(suffix).hasMatch()
            ? suffix : QStringLiteral("jpg");
    const QString appDataLocation = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (appDataLocation.isEmpty())
        return QString();
    const QString directory = appDataLocation + QStringLiteral("/posters");

    return directory + QLatin1Char('/') + QString::fromLatin1(hash) + QLatin1Char('.') + extension;
}

QString PosterCache::cachedFileUrl(const QString &sourceUrl) const
{
    if (sourceUrl.isEmpty())
        return QString();

    const QString path = cacheFilePath(sourceUrl);
    if (path.isEmpty())
        return QString();
    if (!QFileInfo::exists(path))
        return QString();

    return QUrl::fromLocalFile(path).toString();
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

    const QString path = cacheFilePath(sourceUrl);
//    qDebug() << "Poster cache path:" << path;
    if (path.isEmpty())
        return;
    const QFileInfo fileInfo(path);
    if (!QDir().mkpath(fileInfo.path()))
        return;

    pendingSources.insert(key, QStringList() << sourceUrl);
    qDebug() << "Downloading" << url.toString();
    QNetworkReply *reply = networkManager.get(api.buildRequest(url));
    connect(reply, &QNetworkReply::finished, this, [this, reply, key, path]() {
        const QByteArray data = reply->readAll();
        const QVariant statusAttribute = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
        const int statusCode = statusAttribute.isValid() ? statusAttribute.toInt() : 200;
        bool saved = reply->error() == QNetworkReply::NoError && statusCode < 400 && !data.isEmpty();

        if (saved) {
            QSaveFile file(path);
            saved = file.open(QIODevice::WriteOnly) && file.write(data) == data.size() && file.commit();
            qDebug() << "File is saved";
        } else {
            qDebug() << "Failed to download poster" << statusCode << data;
        }

        const QStringList sources = pendingSources.take(key);
        const QString localUrl = saved ? QUrl::fromLocalFile(path).toString() : QString();
        if (!localUrl.isEmpty()) {
            for (const QString &source : sources)
                emit cached(source, localUrl);
        }

        reply->deleteLater();
    });
}
