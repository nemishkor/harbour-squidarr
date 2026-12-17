#ifndef RADARRMOVIEIMAGES_H
#define RADARRMOVIEIMAGES_H

#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QString>

#include "src/models/radarrmovieimage.h"

class RadArrMovieImages
{
public:
    RadArrMovieImages();

    void add(const QJsonArray &json);
    QString getUrlByCoverType(const QString &coverType) const;
    QString getRemoteUrlByCoverType(const QString &coverType) const;

private:
    QList<RadArrMovieImage> images;
};

#endif // RADARRMOVIEIMAGES_H