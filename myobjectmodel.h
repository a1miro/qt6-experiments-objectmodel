#pragma once

#include <QAbstractListModel>
#include <QString>
#include <QVector>

struct MyObject {
    QString name;
    int value;
};

class MyObjectModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum MyRoles {
        NameRole = Qt::UserRole + 1,
        ValueRole
    };

    explicit MyObjectModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;

    QHash<int, QByteArray> roleNames() const override;

    void addObject(const QString &name, int value);

private:
    QVector<MyObject> m_objects;
};