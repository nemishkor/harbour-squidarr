#ifndef APIINFOMODEL_H
#define APIINFOMODEL_H

#include <QObject>

class ApiInfoModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString url READ getUrl WRITE setUrl NOTIFY urlChanged)
    Q_PROPERTY(QString key READ getKey WRITE setKey NOTIFY keyChanged)
    Q_PROPERTY(QString version READ getVersion NOTIFY versionChanged)

public:
    ApiInfoModel(QObject *parent);

    const QString &getUrl() const;
    void setUrl(const QString &newUrl);

    const QString &getKey() const;
    void setKey(const QString &newKey);

    const QString &getVersion() const;
    void setVersion(const QString &newVersion);

private:
    QString url;
    QString key;
    QString version;

signals:
    void urlChanged();
    void keyChanged();
    void versionChanged();
};

#endif // APIINFOMODEL_H
