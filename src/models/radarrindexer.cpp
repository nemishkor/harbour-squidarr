#include "radarrindexer.h"

RadArrIndexer::RadArrIndexer(QObject *parent) : QObject(parent)
{

}

void RadArrIndexer::fill(const QJsonObject &json)
{
    setId(json["id"].toInt());
    setName(json["name"].toString());
    setImplementationName(json["implementationName"].toString());
    setImplementation(json["implementation"].toString());
    setConfigContract(json["configContract"].toString());
    setInfoLink(json["infoLink"].toString());
    setMessage(json["message"].toObject()["message"].toString());
    setMessageType(json["message"].toObject()["type"].toString());
    setEnableRss(json["enableRss"].toBool());
    setEnableAutomaticSearch(json["enableAutomaticSearch"].toBool());
    setEnableInteractiveSearch(json["enableInteractiveSearch"].toBool());
    setSupportsRss(json["supportsRss"].toBool());
    setSupportsSearch(json["supportsSearch"].toBool());
    setProtocol(json["protocol"].toString());
    setPriority(json["priority"].toInt());
    setDownloadClientId(json["downloadClientId"].toInt());
}

int RadArrIndexer::getId() const
{
    return id;
}

void RadArrIndexer::setId(int newId)
{
    if (id == newId)
        return;
    id = newId;
    emit idChanged();
}

const QString &RadArrIndexer::getName() const
{
    return name;
}

void RadArrIndexer::setName(const QString &newName)
{
    if (name == newName)
        return;
    name = newName;
    emit nameChanged();
}

const QString &RadArrIndexer::getImplementationName() const
{
    return implementationName;
}

void RadArrIndexer::setImplementationName(const QString &newImplementationName)
{
    if (implementationName == newImplementationName)
        return;
    implementationName = newImplementationName;
    emit implementationNameChanged();
}

const QString &RadArrIndexer::getImplementation() const
{
    return implementation;
}

void RadArrIndexer::setImplementation(const QString &newImplementation)
{
    if (implementation == newImplementation)
        return;
    implementation = newImplementation;
    emit implementationChanged();
}

const QString &RadArrIndexer::getConfigContract() const
{
    return configContract;
}

void RadArrIndexer::setConfigContract(const QString &newConfigContract)
{
    if (configContract == newConfigContract)
        return;
    configContract = newConfigContract;
    emit configContractChanged();
}

const QString &RadArrIndexer::getInfoLink() const
{
    return infoLink;
}

void RadArrIndexer::setInfoLink(const QString &newInfoLink)
{
    if (infoLink == newInfoLink)
        return;
    infoLink = newInfoLink;
    emit infoLinkChanged();
}

const QString &RadArrIndexer::getMessage() const
{
    return message;
}

void RadArrIndexer::setMessage(const QString &newMessage)
{
    if (message == newMessage)
        return;
    message = newMessage;
    emit messageChanged();
}

const QString &RadArrIndexer::getMessageType() const
{
    return messageType;
}

void RadArrIndexer::setMessageType(const QString &newMessageType)
{
    if (messageType == newMessageType)
        return;
    messageType = newMessageType;
    emit messageTypeChanged();
}

bool RadArrIndexer::getEnableRss() const
{
    return enableRss;
}

void RadArrIndexer::setEnableRss(bool newEnableRss)
{
    if (enableRss == newEnableRss)
        return;
    enableRss = newEnableRss;
    emit enableRssChanged();
}

bool RadArrIndexer::getEnableAutomaticSearch() const
{
    return enableAutomaticSearch;
}

void RadArrIndexer::setEnableAutomaticSearch(bool newEnableAutomaticSearch)
{
    if (enableAutomaticSearch == newEnableAutomaticSearch)
        return;
    enableAutomaticSearch = newEnableAutomaticSearch;
    emit enableAutomaticSearchChanged();
}

bool RadArrIndexer::getEnableInteractiveSearch() const
{
    return enableInteractiveSearch;
}

void RadArrIndexer::setEnableInteractiveSearch(bool newEnableInteractiveSearch)
{
    if (enableInteractiveSearch == newEnableInteractiveSearch)
        return;
    enableInteractiveSearch = newEnableInteractiveSearch;
    emit enableInteractiveSearchChanged();
}

bool RadArrIndexer::getSupportsRss() const
{
    return supportsRss;
}

void RadArrIndexer::setSupportsRss(bool newSupportsRss)
{
    if (supportsRss == newSupportsRss)
        return;
    supportsRss = newSupportsRss;
    emit supportsRssChanged();
}

bool RadArrIndexer::getSupportsSearch() const
{
    return supportsSearch;
}

void RadArrIndexer::setSupportsSearch(bool newSupportsSearch)
{
    if (supportsSearch == newSupportsSearch)
        return;
    supportsSearch = newSupportsSearch;
    emit supportsSearchChanged();
}

const QString &RadArrIndexer::getProtocol() const
{
    return protocol;
}

void RadArrIndexer::setProtocol(const QString &newProtocol)
{
    if (protocol == newProtocol)
        return;
    protocol = newProtocol;
    emit protocolChanged();
}

int RadArrIndexer::getPriority() const
{
    return priority;
}

void RadArrIndexer::setPriority(int newPriority)
{
    if (priority == newPriority)
        return;
    priority = newPriority;
    emit priorityChanged();
}

int RadArrIndexer::getDownloadClientId() const
{
    return downloadClientId;
}

void RadArrIndexer::setDownloadClientId(int newDownloadClientId)
{
    if (downloadClientId == newDownloadClientId)
        return;
    downloadClientId = newDownloadClientId;
    emit downloadClientIdChanged();
}
