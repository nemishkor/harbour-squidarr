#include "radarrmovieimage.h"

RadArrMovieImage::RadArrMovieImage()
{

}

const QString &RadArrMovieImage::getCoverType() const
{
    return coverType;
}

void RadArrMovieImage::setCoverType(const QString &newCoverType)
{
    coverType = newCoverType;
}

const QString &RadArrMovieImage::getUrl() const
{
    return url;
}

void RadArrMovieImage::setUrl(const QString &newUrl)
{
    url = newUrl;
}

const QString &RadArrMovieImage::getRemoteUrl() const
{
    return remoteUrl;
}

void RadArrMovieImage::setRemoteUrl(const QString &newRemoteUrl)
{
    remoteUrl = newRemoteUrl;
}