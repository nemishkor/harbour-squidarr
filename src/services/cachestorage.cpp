#include "cachestorage.h"

#include <QDir>
#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>
#include <QUrl>

CacheStorage::CacheStorage(const QString &name, QObject *parent) : QObject(parent), name(name)
{
}

QString CacheStorage::directoryPath() const
{
    const QString appDataLocation = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (appDataLocation.isEmpty())
        return QString();

    if (name.isEmpty())
        return appDataLocation;

    return appDataLocation + QLatin1Char('/') + name;
}

QString CacheStorage::filePath(const QString &key) const
{
    if (key.isEmpty())
        return QString();

    const QString directory = directoryPath();
    if (directory.isEmpty())
        return QString();

    return directory + QLatin1Char('/') + key;
}

QString CacheStorage::fileUrl(const QString &key) const
{
    const QString path = filePath(key);
    if (path.isEmpty() || !QFileInfo::exists(path))
        return QString();

    return QUrl::fromLocalFile(path).toString();
}

bool CacheStorage::contains(const QString &key) const
{
    const QString path = filePath(key);

    return !path.isEmpty() && QFileInfo::exists(path);
}

QByteArray CacheStorage::read(const QString &key) const
{
    const QString path = filePath(key);
    if (path.isEmpty())
        return QByteArray();

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return QByteArray();

    return file.readAll();
}

bool CacheStorage::write(const QString &key, const QByteArray &data) const
{
    const QString path = filePath(key);
    if (path.isEmpty())
        return false;

    const QFileInfo fileInfo(path);
    if (!QDir().mkpath(fileInfo.path()))
        return false;

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    if (file.write(data) != data.size())
        return false;

    return file.commit();
}

bool CacheStorage::remove(const QString &key) const
{
    const QString path = filePath(key);
    if (path.isEmpty())
        return false;

    return QFile::remove(path);
}

QJsonDocument CacheStorage::readDocument(const QString &key) const
{
    const QByteArray data = read(key);
    if (data.isEmpty())
        return QJsonDocument();

    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError) {
        qWarning() << "CacheStorage: failed to parse cached JSON" << filePath(key) << error.errorString();
        return QJsonDocument();
    }

    return document;
}

QJsonArray CacheStorage::readArray(const QString &key) const
{
    const QJsonDocument document = readDocument(key);
    if (!document.isArray())
        return QJsonArray();

    return document.array();
}

QJsonObject CacheStorage::readObject(const QString &key) const
{
    const QJsonDocument document = readDocument(key);
    if (!document.isObject())
        return QJsonObject();

    return document.object();
}

bool CacheStorage::write(const QString &key, const QJsonDocument &document) const
{
    return write(key, document.toJson(QJsonDocument::Compact));
}

bool CacheStorage::write(const QString &key, const QJsonArray &array) const
{
    return write(key, QJsonDocument(array));
}

bool CacheStorage::write(const QString &key, const QJsonObject &object) const
{
    return write(key, QJsonDocument(object));
}
