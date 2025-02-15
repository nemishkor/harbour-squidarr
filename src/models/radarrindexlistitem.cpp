#include "radarrindexlistitem.h"

RadArrIndexListItem::RadArrIndexListItem()
{

}

int RadArrIndexListItem::getId() const
{
    return id;
}

void RadArrIndexListItem::setId(int newId)
{
    id = newId;
}

const QString &RadArrIndexListItem::getName() const
{
    return name;
}

void RadArrIndexListItem::setName(const QString &newName)
{
    name = newName;
}

const QString &RadArrIndexListItem::getImplementationName() const
{
    return implementationName;
}

void RadArrIndexListItem::setImplementationName(const QString &newImplementationName)
{
    implementationName = newImplementationName;
}

const QString &RadArrIndexListItem::getImplementation() const
{
    return implementation;
}

void RadArrIndexListItem::setImplementation(const QString &newImplementation)
{
    implementation = newImplementation;
}

const QString &RadArrIndexListItem::getConfigContract() const
{
    return configContract;
}

void RadArrIndexListItem::setConfigContract(const QString &newConfigContract)
{
    configContract = newConfigContract;
}

const QString &RadArrIndexListItem::getInfoLink() const
{
    return infoLink;
}

void RadArrIndexListItem::setInfoLink(const QString &newInfoLink)
{
    infoLink = newInfoLink;
}

const QString &RadArrIndexListItem::getMessage() const
{
    return message;
}

void RadArrIndexListItem::setMessage(const QString &newMessage)
{
    message = newMessage;
}

const QString &RadArrIndexListItem::getMessageType() const
{
    return messageType;
}

void RadArrIndexListItem::setMessageType(const QString &newMessageType)
{
    messageType = newMessageType;
}

bool RadArrIndexListItem::getEnableRss() const
{
    return enableRss;
}

void RadArrIndexListItem::setEnableRss(bool newEnableRss)
{
    enableRss = newEnableRss;
}

bool RadArrIndexListItem::getEnableAutomaticSearch() const
{
    return enableAutomaticSearch;
}

void RadArrIndexListItem::setEnableAutomaticSearch(bool newEnableAutomaticSearch)
{
    enableAutomaticSearch = newEnableAutomaticSearch;
}

bool RadArrIndexListItem::getEnableInteractiveSearch() const
{
    return enableInteractiveSearch;
}

void RadArrIndexListItem::setEnableInteractiveSearch(bool newEnableInteractiveSearch)
{
    enableInteractiveSearch = newEnableInteractiveSearch;
}

bool RadArrIndexListItem::getSupportsRss() const
{
    return supportsRss;
}

void RadArrIndexListItem::setSupportsRss(bool newSupportsRss)
{
    supportsRss = newSupportsRss;
}

bool RadArrIndexListItem::getSupportsSearch() const
{
    return supportsSearch;
}

void RadArrIndexListItem::setSupportsSearch(bool newSupportsSearch)
{
    supportsSearch = newSupportsSearch;
}

const QString &RadArrIndexListItem::getProtocol() const
{
    return protocol;
}

void RadArrIndexListItem::setProtocol(const QString &newProtocol)
{
    protocol = newProtocol;
}

int RadArrIndexListItem::getPriority() const
{
    return priority;
}

void RadArrIndexListItem::setPriority(int newPriority)
{
    priority = newPriority;
}

int RadArrIndexListItem::getDownloadClientId() const
{
    return downloadClientId;
}

void RadArrIndexListItem::setDownloadClientId(int newDownloadClientId)
{
    downloadClientId = newDownloadClientId;
}
