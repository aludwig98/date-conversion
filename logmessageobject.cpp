#include "logmessageobject.h"

LogMessageObject::LogMessageObject(const QString &text, QObject *parent)
    : QObject{parent},
    m_text{text}
{}

QString LogMessageObject::text() const
{
    return m_text;
}
