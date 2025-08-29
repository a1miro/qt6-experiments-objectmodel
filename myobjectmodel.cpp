#include "myobjectmodel.h"

MyObjectModel::MyObjectModel(QObject *parent)
    : QAbstractListModel(parent)
{
    // Optional: populate with sample data
    addObject("First", 1);
    addObject("Second", 2);
}

int MyObjectModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_objects.size();
}

QVariant MyObjectModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_objects.size())
        return {};

    const MyObject &obj = m_objects.at(index.row());
    switch (role) {
    case NameRole:
        return obj.name;
    case ValueRole:
        return obj.value;
    default:
        return {};
    }
}

QHash<int, QByteArray> MyObjectModel::roleNames() const
{
    return {
        { NameRole, "name" },
        { ValueRole, "value" }
    };
}

void MyObjectModel::addObject(const QString &name, int value)
{
    beginInsertRows(QModelIndex(), m_objects.size(), m_objects.size());
    m_objects.append({name, value});
    endInsertRows();
}