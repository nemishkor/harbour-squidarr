#ifndef APIINFOMODEL_H
#define APIINFOMODEL_H

#include <QObject>

#include "src/models/arrtype.h"

class ApiInfoModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString url READ getUrl WRITE setUrl NOTIFY urlChanged)
    Q_PROPERTY(QString key READ getKey WRITE setKey NOTIFY keyChanged)
    Q_PROPERTY(QString version READ getVersion NOTIFY versionChanged)
    Q_PROPERTY(ArrType::Type type READ getType WRITE setType NOTIFY typeChanged)

public:
    ApiInfoModel(QObject *parent = nullptr);

    const QString &getUrl() const;
    void setUrl(const QString &newUrl);

    const QString &getKey() const;
    void setKey(const QString &newKey);

    const QString &getVersion() const;
    void setVersion(const QString &newVersion);

    ArrType::Type getType() const;
    void setType(ArrType::Type newType);

private:
    ArrType::Type type;
    QString url;
    QString key;
    QString version;

signals:
    void urlChanged();
    void keyChanged();
    void versionChanged();
    void typeChanged();
};

#endif // APIINFOMODEL_H
