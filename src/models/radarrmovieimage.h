#ifndef RADARRMOVIEIMAGE_H
#define RADARRMOVIEIMAGE_H

#include <QString>

class RadArrMovieImage
{
public:
    RadArrMovieImage();

    const QString &getCoverType() const;
    void setCoverType(const QString &newCoverType);

    const QString &getUrl() const;
    void setUrl(const QString &newUrl);

    const QString &getRemoteUrl() const;
    void setRemoteUrl(const QString &newRemoteUrl);

private:
    QString coverType;
    QString url;
    QString remoteUrl;
};

#endif // RADARRMOVIEIMAGE_H