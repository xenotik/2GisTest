#pragma once

#include <QAbstractListModel>

struct HistogramItem
{
    QString name;
    quint64 count;
};

class HistogramModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum HistogramRoles
    {
        NameRole = Qt::UserRole + 1,
        CountRole
    };

    typedef std::shared_ptr<QList<HistogramItem>> HistogramListPtr;
    explicit HistogramModel(QObject* parent = nullptr);

    Q_INVOKABLE void reset(HistogramListPtr statistics);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;
    void clear();

signals:

private:
    QList<HistogramItem> _data;
};
