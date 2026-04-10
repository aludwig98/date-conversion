#ifndef QABSTRACTMODELBASE_H
#define QABSTRACTMODELBASE_H

#include <QAbstractListModel>

class QAbstractModelBase : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int count READ count NOTIFY countChanged)
    Q_PROPERTY(QString keyRole READ keyRole WRITE setKeyRole NOTIFY keyRoleChanged)
public:
    enum ModelRoles {
        ElementRole = Qt::UserRole
    };
    Q_ENUM(ModelRoles)

    QAbstractModelBase(QObject *parent = nullptr);
    virtual ~QAbstractModelBase() {}

    virtual int rowCount(const QModelIndex &parent) const Q_DECL_OVERRIDE;
    virtual QVariant data(const QModelIndex &index, int role) const Q_DECL_OVERRIDE = 0;
    virtual QHash<int, QByteArray> roleNames() const Q_DECL_OVERRIDE;

protected:
    void setCount(const int value);

private:
    struct CustomRoles : public QHash<int, QByteArray>
    {
        CustomRoles()
        {
            (*this)[ElementRole] = "ElementRole";
        }
    };
    CustomRoles roleNames_;

    // =========================================================================
    // Properties
    // =========================================================================
    // Property getters
public:
    int count() const;
    QString keyRole() const;

    // Property setters
public slots:
    void setKeyRole(QString keyRole);

    // Property notifiers
signals:
    void countChanged(int count);
    void keyRoleChanged(QString keyRole);

    // Property variables
private:
    int count_;
    QString keyRole_;

    // =========================================================================
    // End properties
    // =========================================================================
};

#endif // QABSTRACTMODELBASE_H
