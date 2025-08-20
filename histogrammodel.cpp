#include "histogrammodel.h"
#include <experimental/random>

HistogramModel::HistogramModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

void HistogramModel::reset(HistogramListPtr statistics)
{
    beginResetModel();
    _data.clear();
    for(auto& it : *std::as_const(statistics))
        _data.push_back(it);
    endResetModel();
}


int HistogramModel::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid())
        return 0;

    return _data.size();
}

QVariant HistogramModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid())
    {
        return QVariant();
    }

    const auto& item = _data[index.row()];

    switch (role)
    {
    case NameRole:
        return item.name;
    case CountRole:
        return item.count;
    default:
        return QVariant();
    }
}

QHash<int, QByteArray> HistogramModel::roleNames() const
{
    QHash<int, QByteArray> roles;
    roles[NameRole] = "name";   // строчные!
    roles[CountRole] = "count"; // строчные!
    return roles;
}

void HistogramModel::clear()
{
    _data.clear();
    reset(HistogramListPtr());
}
