#ifndef RADARRINDEXER_H
#define RADARRINDEXER_H

#include <QObject>
#include <QJsonObject>

class RadArrIndexer : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int entityId READ getId WRITE setId NOTIFY idChanged)
    Q_PROPERTY(QString name READ getName WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(QString implementationName READ getImplementationName WRITE setImplementationName NOTIFY implementationNameChanged)
    Q_PROPERTY(QString implementation READ getImplementation WRITE setImplementation NOTIFY implementationChanged)
    Q_PROPERTY(QString configContract READ getConfigContract WRITE setConfigContract NOTIFY configContractChanged)
    Q_PROPERTY(QString infoLink READ getInfoLink WRITE setInfoLink NOTIFY infoLinkChanged)
    Q_PROPERTY(QString message READ getMessage WRITE setMessage NOTIFY messageChanged)
    Q_PROPERTY(QString messageType READ getMessageType WRITE setMessageType NOTIFY messageTypeChanged)
    Q_PROPERTY(bool enableRss READ getEnableRss WRITE setEnableRss NOTIFY enableRssChanged)
    Q_PROPERTY(bool enableAutomaticSearch READ getEnableAutomaticSearch WRITE setEnableAutomaticSearch NOTIFY enableAutomaticSearchChanged)
    Q_PROPERTY(bool enableInteractiveSearch READ getEnableInteractiveSearch WRITE setEnableInteractiveSearch NOTIFY enableInteractiveSearchChanged)
    Q_PROPERTY(bool supportsRss READ getSupportsRss WRITE setSupportsRss NOTIFY supportsRssChanged)
    Q_PROPERTY(bool supportsSearch READ getSupportsSearch WRITE setSupportsSearch NOTIFY supportsSearchChanged)
    Q_PROPERTY(QString protocol READ getProtocol WRITE setProtocol NOTIFY protocolChanged)
    Q_PROPERTY(int priority READ getPriority WRITE setPriority NOTIFY priorityChanged)
    Q_PROPERTY(int downloadClientId READ getDownloadClientId WRITE setDownloadClientId NOTIFY downloadClientIdChanged)

public:
    RadArrIndexer(QObject *parent = nullptr);

    void fill(const QJsonObject &json);

    int getId() const;
    void setId(int newId);

    const QString &getName() const;
    void setName(const QString &newName);

    const QString &getImplementationName() const;
    void setImplementationName(const QString &newImplementationName);

    const QString &getImplementation() const;
    void setImplementation(const QString &newImplementation);

    const QString &getConfigContract() const;
    void setConfigContract(const QString &newConfigContract);

    const QString &getInfoLink() const;
    void setInfoLink(const QString &newInfoLink);

    const QString &getMessage() const;
    void setMessage(const QString &newMessage);

    const QString &getMessageType() const;
    void setMessageType(const QString &newMessageType);

    bool getEnableRss() const;
    void setEnableRss(bool newEnableRss);

    bool getEnableAutomaticSearch() const;
    void setEnableAutomaticSearch(bool newEnableAutomaticSearch);

    bool getEnableInteractiveSearch() const;
    void setEnableInteractiveSearch(bool newEnableInteractiveSearch);

    bool getSupportsRss() const;
    void setSupportsRss(bool newSupportsRss);

    bool getSupportsSearch() const;
    void setSupportsSearch(bool newSupportsSearch);

    const QString &getProtocol() const;
    void setProtocol(const QString &newProtocol);

    int getPriority() const;
    void setPriority(int newPriority);

    int getDownloadClientId() const;
    void setDownloadClientId(int newDownloadClientId);

private:
    int id;
    QString name;
    QString implementationName;
    QString implementation;
    QString configContract;
    QString infoLink;
    QString message;
    QString messageType;
    bool enableRss;
    bool enableAutomaticSearch;
    bool enableInteractiveSearch;
    bool supportsRss;
    bool supportsSearch;
    QString protocol;
    int priority;
    int downloadClientId;

signals:
    void idChanged();
    void nameChanged();
    void implementationNameChanged();
    void implementationChanged();
    void configContractChanged();
    void infoLinkChanged();
    void messageChanged();
    void messageTypeChanged();
    void enableRssChanged();
    void enableAutomaticSearchChanged();
    void enableInteractiveSearchChanged();
    void supportsRssChanged();
    void supportsSearchChanged();
    void protocolChanged();
    void priorityChanged();
    void downloadClientIdChanged();
};

#endif // RADARRINDEXER_H
