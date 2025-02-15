#ifndef RADARRINDEXLISTITEM_H
#define RADARRINDEXLISTITEM_H

#include <QString>

class RadArrIndexListItem
{
public:
    RadArrIndexListItem();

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
};

#endif // RADARRINDEXLISTITEM_H
