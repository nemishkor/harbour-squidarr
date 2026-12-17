#include "radarrmovieimages.h"

RadArrMovieImages::RadArrMovieImages()
{

}

void RadArrMovieImages::add(const QJsonArray &json)
{
    images.clear();

    for (QJsonArray::const_iterator it = json.constBegin(); it != json.constEnd(); it++) {
        QJsonObject imageJson = it->toObject();
        RadArrMovieImage image;
        image.setCoverType(imageJson["coverType"].toString());
        image.setUrl(imageJson["url"].toString());
        image.setRemoteUrl(imageJson["remoteUrl"].toString());
        images.append(image);
    }
}

QString RadArrMovieImages::getUrlByCoverType(const QString &coverType) const
{
    for (QList<RadArrMovieImage>::const_iterator it = images.constBegin(); it != images.constEnd(); it++) {
        if (it->getCoverType() == coverType)
            return it->getUrl();
    }

    return QString();
}

QString RadArrMovieImages::getRemoteUrlByCoverType(const QString &coverType) const
{
    for (QList<RadArrMovieImage>::const_iterator it = images.constBegin(); it != images.constEnd(); it++) {
        if (it->getCoverType() == coverType)
            return it->getRemoteUrl();
    }

    return QString();
}