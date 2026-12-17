#include "radarrmovielistitem.h"

RadArrMovieListItem::RadArrMovieListItem() :
    imdbRating(0)
{

}

int RadArrMovieListItem::getId() const
{
    return id;
}

void RadArrMovieListItem::setId(int newId)
{
    id = newId;
}

const QString &RadArrMovieListItem::getTitle() const
{
    return title;
}

void RadArrMovieListItem::setTitle(const QString &newTitle)
{
    title = newTitle;
}

const QString &RadArrMovieListItem::getOriginalTitle() const
{
    return originalTitle;
}

void RadArrMovieListItem::setOriginalTitle(const QString &newOriginalTitle)
{
    originalTitle = newOriginalTitle;
}

const QString &RadArrMovieListItem::getSortTitle() const
{
    return sortTitle;
}

void RadArrMovieListItem::setSortTitle(const QString &newSortTitle)
{
    sortTitle = newSortTitle;
}

int RadArrMovieListItem::getYear() const
{
    return year;
}

void RadArrMovieListItem::setYear(int newYear)
{
    year = newYear;
}

const QString &RadArrMovieListItem::getStatus() const
{
    return status;
}

void RadArrMovieListItem::setStatus(const QString &newStatus)
{
    status = newStatus;
}

const QString &RadArrMovieListItem::getOverview() const
{
    return overview;
}

void RadArrMovieListItem::setOverview(const QString &newOverview)
{
    overview = newOverview;
}

bool RadArrMovieListItem::getMonitored() const
{
    return monitored;
}

void RadArrMovieListItem::setMonitored(bool newMonitored)
{
    monitored = newMonitored;
}

bool RadArrMovieListItem::getHasFile() const
{
    return hasFile;
}

void RadArrMovieListItem::setHasFile(bool newHasFile)
{
    hasFile = newHasFile;
}

bool RadArrMovieListItem::getIsAvailable() const
{
    return isAvailable;
}

void RadArrMovieListItem::setIsAvailable(bool newIsAvailable)
{
    isAvailable = newIsAvailable;
}

int RadArrMovieListItem::getRuntime() const
{
    return runtime;
}

void RadArrMovieListItem::setRuntime(int newRuntime)
{
    runtime = newRuntime;
}

const QString &RadArrMovieListItem::getStudio() const
{
    return studio;
}

void RadArrMovieListItem::setStudio(const QString &newStudio)
{
    studio = newStudio;
}

const RadArrMovieImages &RadArrMovieListItem::getImages() const
{
    return images;
}

void RadArrMovieListItem::setImages(const RadArrMovieImages &newImages)
{
    images = newImages;
}

const QString &RadArrMovieListItem::getPosterUrl() const
{
    return posterUrl;
}

void RadArrMovieListItem::setPosterUrl(const QString &newPosterUrl)
{
    posterUrl = newPosterUrl;
}

const QString &RadArrMovieListItem::getRemotePosterUrl() const
{
    return remotePosterUrl;
}

void RadArrMovieListItem::setRemotePosterUrl(const QString &newRemotePosterUrl)
{
    remotePosterUrl = newRemotePosterUrl;
}

const QString &RadArrMovieListItem::getAdded() const
{
    return added;
}

void RadArrMovieListItem::setAdded(const QString &newAdded)
{
    added = newAdded;
}

const QString &RadArrMovieListItem::getReleaseDate() const
{
    return releaseDate;
}

void RadArrMovieListItem::setReleaseDate(const QString &newReleaseDate)
{
    releaseDate = newReleaseDate;
}

double RadArrMovieListItem::getImdbRating() const
{
    return imdbRating;
}

void RadArrMovieListItem::setImdbRating(double newImdbRating)
{
    imdbRating = newImdbRating;
}