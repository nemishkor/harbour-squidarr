#include "radarrmovieslistmodel.h"

#include <QDebug>

#include <algorithm>

RadArrMoviesListModel::RadArrMoviesListModel(QObject *parent) : QAbstractListModel(parent)
{

}

int RadArrMoviesListModel::rowCount(const QModelIndex &) const
{
    return items.size();
}

QVariant RadArrMoviesListModel::data(const QModelIndex &index, int role) const
{
    if (index.row() < 0 || index.row() >= items.count())
        return QVariant();

    const RadArrMovieListItem &item = items[index.row()];
    if (role == IdRole)
        return item.getId();
    if (role == TitleRole)
        return item.getTitle();
    if (role == YearRole)
        return item.getYear();
    if (role == StatusRole)
        return item.getStatus();
    if (role == MonitoredRole)
        return item.getMonitored();
    if (role == HasFileRole)
        return item.getHasFile();
    if (role == IsAvailableRole)
        return item.getIsAvailable();
    if (role == PosterUrlRole)
        return item.getPosterUrl();
    if (role == RemotePosterUrlRole)
        return item.getRemotePosterUrl();
    if (role == AddedRole)
        return item.getAdded();
    if (role == ReleaseDateRole)
        return item.getReleaseDate();
    if (role == ImdbRatingRole)
        return item.getImdbRating();
    return QVariant();
}

void RadArrMoviesListModel::add(const RadArrMovieListItem &item)
{
    beginInsertRows(QModelIndex(), rowCount(), rowCount());
    items.append(item);
    endInsertRows();
}

void RadArrMoviesListModel::add(const QJsonDocument &json)
{
    qDebug() << "RadArrMoviesListModel: add with JSON document";
    QJsonArray jsonItems = json.array();

    for (QJsonArray::const_iterator it = jsonItems.constBegin(); it != jsonItems.constEnd(); it++)
        add(it->toObject());

    qDebug() << "RadArrMoviesListModel: add with JSON document - done";
}

void RadArrMoviesListModel::add(const QJsonObject &json)
{
    RadArrMovieListItem item;
    item.setId(json["id"].toInt());
    item.setTitle(json["title"].toString());
    item.setOriginalTitle(json["originalTitle"].toString());
    item.setSortTitle(json["sortTitle"].toString());
    item.setYear(json["year"].toInt());
    item.setStatus(json["status"].toString());
    item.setOverview(json["overview"].toString());
    item.setMonitored(json["monitored"].toBool());
    item.setHasFile(json["hasFile"].toBool());
    item.setIsAvailable(json["isAvailable"].toBool());
    item.setRuntime(json["runtime"].toInt());
    item.setStudio(json["studio"].toString());

    RadArrMovieImages images;
    images.add(json["images"].toArray());
    item.setImages(images);
    item.setPosterUrl(json["posterUrl"].toString());
    item.setRemotePosterUrl(json["remotePosterUrl"].toString());
    item.setAdded(json["added"].toString());
    item.setReleaseDate(json["releaseDate"].toString());
    item.setImdbRating(json["ratings"].toObject()["imdb"].toObject()["value"].toDouble());
    add(item);
}

void RadArrMoviesListModel::clear()
{
    beginResetModel();
    items.clear();
    endResetModel();
}

void RadArrMoviesListModel::updatePosterUrl(const QString &sourceUrl, const QString &localUrl)
{
    if (sourceUrl.isEmpty() || localUrl.isEmpty())
        return;

    for (int row = 0; row < items.size(); row++) {
        if (items[row].getPosterUrl() != sourceUrl)
            continue;

        items[row].setPosterUrl(localUrl);
        const QModelIndex itemIndex = index(row, 0);
        emit dataChanged(itemIndex, itemIndex, QVector<int>() << PosterUrlRole);
    }
}

void RadArrMoviesListModel::sortBy(const QString &field)
{
    if (items.isEmpty())
        return;

    qDebug() << "RadArrMoviesListModel: sort by" << field;

    beginResetModel();
    std::stable_sort(items.begin(), items.end(),
                     [&field](const RadArrMovieListItem &left, const RadArrMovieListItem &right) {
        if (field == "ratings.imdb")
            return left.getImdbRating() > right.getImdbRating();
        if (field == "year")
            return left.getYear() > right.getYear();
        if (field == "releaseDate")
            return left.getReleaseDate() > right.getReleaseDate();
        if (field == "status")
            return left.getStatus().compare(right.getStatus(), Qt::CaseInsensitive) < 0;
        return left.getAdded() > right.getAdded();
    });
    endResetModel();
}

QHash<int, QByteArray> RadArrMoviesListModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[IdRole] = "id";
    roles[TitleRole] = "title";
    roles[YearRole] = "year";
    roles[StatusRole] = "status";
    roles[MonitoredRole] = "monitored";
    roles[HasFileRole] = "hasFile";
    roles[IsAvailableRole] = "isAvailable";
    roles[PosterUrlRole] = "posterUrl";
    roles[RemotePosterUrlRole] = "remotePosterUrl";
    roles[AddedRole] = "added";
    roles[ReleaseDateRole] = "releaseDate";
    roles[ImdbRatingRole] = "imdbRating";
    return roles;
}