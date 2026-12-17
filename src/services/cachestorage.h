#ifndef CACHESTORAGE_H
#define CACHESTORAGE_H

#include <QByteArray>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QString>

class CacheStorage : public QObject
{
    Q_OBJECT

public:
    explicit CacheStorage(const QString &name, QObject *parent = nullptr);

    QString filePath(const QString &key) const;
    QString fileUrl(const QString &key) const;
    bool contains(const QString &key) const;

    QByteArray read(const QString &key) const;
    bool write(const QString &key, const QByteArray &data) const;
    bool remove(const QString &key) const;

    QJsonDocument readDocument(const QString &key) const;
    QJsonArray readArray(const QString &key) const;
    QJsonObject readObject(const QString &key) const;

    bool write(const QString &key, const QJsonDocument &document) const;
    bool write(const QString &key, const QJsonArray &array) const;
    bool write(const QString &key, const QJsonObject &object) const;

private:
    const QString name;

    QString directoryPath() const;
};

#endif // CACHESTORAGE_H
