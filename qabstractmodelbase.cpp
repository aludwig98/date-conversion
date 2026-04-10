#include "qabstractmodelbase.h"

QAbstractModelBase::QAbstractModelBase(QObject *parent) :
    QAbstractListModel(parent),
    count_(0)
{

}

int QAbstractModelBase::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return count();
}

QHash<int, QByteArray> QAbstractModelBase::roleNames() const
{
    return roleNames_;
}

void QAbstractModelBase::setCount(const int value)
{
    if (count_ != value)
    {
        count_ = value;
        emit countChanged(count_);
    }
}

int QAbstractModelBase::count() const
{
    return count_;
}

QString QAbstractModelBase::keyRole() const
{
    return keyRole_;
}

void QAbstractModelBase::setKeyRole(QString keyRole)
{
    if (keyRole_ == keyRole)
        return;

    keyRole_ = keyRole;
    emit keyRoleChanged(keyRole_);
}
