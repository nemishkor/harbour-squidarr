#ifndef RADARRMOVIESLISTMODEL_H
#define RADARRMOVIESLISTMODEL_H

#include <QAbstractListModel>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "src/models/radarrmovielistitem.h"

class RadArrMoviesListModel : public QAbstractListModel
{
public:
    RadArrMoviesListModel(QObject *parent);
    int rowCount(const QModelIndex & = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    void add(const RadArrMovieListItem &item);
    void add(const QJsonDocument &json);
    void add(const QJsonObject &json);
    void clear();
    void updatePosterUrl(const QString &sourceUrl, const QString &localUrl);
    void sortBy(const QString &field);

protected:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        TitleRole,
        YearRole,
        StatusRole,
        MonitoredRole,
        HasFileRole,
        IsAvailableRole,
        PosterUrlRole,
        RemotePosterUrlRole,
        AddedRole,
        ReleaseDateRole,
        ImdbRatingRole,
    };
    QList<RadArrMovieListItem> items;
    QHash<int, QByteArray> roleNames() const override;
};

#endif // RADARRMOVIESLISTMODEL_H