#ifndef RADARRMOVIELISTITEM_H
#define RADARRMOVIELISTITEM_H

#include <QString>

#include "src/models/radarrmovieimages.h"

class RadArrMovieListItem
{
public:
    RadArrMovieListItem();

    int getId() const;
    void setId(int newId);

    const QString &getTitle() const;
    void setTitle(const QString &newTitle);

    const QString &getOriginalTitle() const;
    void setOriginalTitle(const QString &newOriginalTitle);

    const QString &getSortTitle() const;
    void setSortTitle(const QString &newSortTitle);

    int getYear() const;
    void setYear(int newYear);

    const QString &getStatus() const;
    void setStatus(const QString &newStatus);

    const QString &getOverview() const;
    void setOverview(const QString &newOverview);

    bool getMonitored() const;
    void setMonitored(bool newMonitored);

    bool getHasFile() const;
    void setHasFile(bool newHasFile);

    bool getIsAvailable() const;
    void setIsAvailable(bool newIsAvailable);

    int getRuntime() const;
    void setRuntime(int newRuntime);

    const QString &getStudio() const;
    void setStudio(const QString &newStudio);

    const RadArrMovieImages &getImages() const;
    void setImages(const RadArrMovieImages &newImages);

    const QString &getPosterUrl() const;
    void setPosterUrl(const QString &newPosterUrl);

    const QString &getRemotePosterUrl() const;
    void setRemotePosterUrl(const QString &newRemotePosterUrl);

    const QString &getAdded() const;
    void setAdded(const QString &newAdded);

    const QString &getReleaseDate() const;
    void setReleaseDate(const QString &newReleaseDate);

    double getImdbRating() const;
    void setImdbRating(double newImdbRating);

private:
    int id;
    QString title;
    QString originalTitle;
    QString sortTitle;
    int year;
    QString status;
    QString overview;
    bool monitored;
    bool hasFile;
    bool isAvailable;
    int runtime;
    QString studio;
    RadArrMovieImages images;
    QString posterUrl;
    QString remotePosterUrl;
    QString added;
    QString releaseDate;
    double imdbRating;
};

#endif // RADARRMOVIELISTITEM_H