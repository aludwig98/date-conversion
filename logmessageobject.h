#ifndef LOGMESSAGEOBJECT_H
#define LOGMESSAGEOBJECT_H

#include <QObject>

class LogMessageObject : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString text READ text CONSTANT FINAL)
public:
    explicit LogMessageObject(const QString &text, QObject *parent);

    QString text() const;

private:
    QString m_text;
};

#endif // LOGMESSAGEOBJECT_H
