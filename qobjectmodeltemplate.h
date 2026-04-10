#ifndef QOBJECTMODELTEMPLATE_H
#define QOBJECTMODELTEMPLATE_H

#include "qabstractmodelbase.h"

template<class Element>
class QObjectModelTemplate : public QAbstractModelBase
{
public:
    QObjectModelTemplate(QObject *parent = nullptr) :
        QAbstractModelBase(parent)
    {

    }

    virtual ~QObjectModelTemplate()
    {
        qDeleteAll(elements_);
        elements_.clear();
    }

    virtual QVariant data(const QModelIndex &index, int role) const Q_DECL_OVERRIDE
    {
        QVariant dataVal;
        int row = index.row();
        if (row >= 0 && row < elements_.size())
        {
            if (roleNames().contains(role))
            {
                dataVal = QVariant::fromValue(elements_.at(row));
            }
        }
        return dataVal;
    }

    virtual Element *elementAt(const int index) const
    {
        Element *element = Q_NULLPTR;
        if (index >= 0 && index < count())
        {
            element = elements_.at(index);
        }
        return element;
    }

    virtual Element *elementByKeyRole(const QVariant &keyRole)
    {
        Element *returnVal = nullptr;
        if (keyRoleCache_.contains(keyRole))
        {
            returnVal = elementAt(keyRoleCache_.indexOf(keyRole));
        }
        return returnVal;
    }

    virtual bool appendElement(Element *element)
    {
        beginInsertRows(QModelIndex(), elements_.size(), elements_.size());
        elements_.append(element);
        addKeyRoleToCache(element);
        endInsertRows();

        // Update the count
        setCount(elements_.size());

        // Success
        return true;
    }

    virtual bool prependElement(Element *element)
    {
        beginInsertRows(QModelIndex(), 0, 0);
        elements_.prepend(element);
        addKeyRoleToCache(0, element);
        endInsertRows();

        // Update the count
        setCount(elements_.size());

        // Success
        return true;
    }

    virtual bool removeElement(Element *element)
    {
        int index = elements_.indexOf(element);
        if (index == -1)
        {
            return false;
        }
        // Delete the element
        QObject *obj = qobject_cast<QObject*>(element);
        if (obj)
        {
            obj->deleteLater();
            obj  = nullptr;
        }
        // Start removing the elements
        beginRemoveRows(QModelIndex(), index, index);
        elements_.remove(index);
        removeKeyRoleFromCache(index);
        endRemoveRows();        

        // Update the count
        setCount(elements_.size());

        // Success
        return true;
    }

    virtual void removeRange(int startIndex, int count)
    {
        beginRemoveRows(QModelIndex(), startIndex, startIndex + count);
        for (int ind = startIndex; ind < (startIndex + count); ++ind)
        {
            Element *element = elements_.at(ind);
            QObject *obj = qobject_cast<QObject*>(element);
            if (obj)
            {
                obj->deleteLater();
                obj = nullptr;
                element = nullptr;
            }
        }
        elements_.remove(startIndex, count);
        removeKeyRoleFromCache(startIndex, count);
        endRemoveRows();

        // Update the count
        setCount(elements_.size());
    }

    virtual void removeAll()
    {
        if (elements_.size() == 0)
            return;

        beginRemoveRows(QModelIndex(), 0, this->count()-1);
        qDeleteAll(elements_);
        elements_.clear();
        keyRoleCache_.clear();
        endRemoveRows();

        // Update the count
        setCount(elements_.size());
    }

    virtual int indexOf(Element *element)
    {
        return elements_.indexOf(element);
    }

protected:
    virtual void addKeyRoleToCache(int index, Element *element)
    {
        Element *obj = qobject_cast<Element*>(element);
        if (obj)
        {
            QVariant keyRoleValue = obj->property(keyRole().toStdString().c_str());
            if (!keyRoleValue.isNull())
            {
                keyRoleCache_.insert(index, keyRoleValue);
            }
        }
    }

    virtual void addKeyRoleToCache(Element *element)
    {
        Element *obj = qobject_cast<Element*>(element);
        if (obj)
        {
            QVariant keyRoleValue = obj->property(keyRole().toStdString().c_str());
            if (!keyRoleValue.isNull())
            {
                keyRoleCache_ << keyRoleValue;
            }
        }
    }

    virtual void removeKeyRoleFromCache(int index)
    {
        if (index >= 0 && index < keyRoleCache_.size())
        {
            keyRoleCache_.removeAt(index);
        }
    }

    virtual void removeKeyRoleFromCache(int startIndex, int count)
    {
        for (int ind = 0; ind < count; ++ind)
        {
            int removeIndex = startIndex + ind;
            if (removeIndex >= 0 && removeIndex < keyRoleCache_.size())
            {
                keyRoleCache_.removeAt(removeIndex);
            }
        }
    }

protected:
    QVector<Element*> elements_;
    QVariantList keyRoleCache_;
};

#endif // QOBJECTMODELTEMPLATE_H
