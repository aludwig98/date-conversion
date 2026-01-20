#include <displaysession.h>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QFile>

DisplaySession::DisplaySession(QObject *parent)
    : QObject{parent},
    m_engine{new QQmlApplicationEngine(this)}
{
    m_engine->rootContext()->setContextObject(this);
}

DisplaySession::~DisplaySession()
{

}

void DisplaySession::start()
{
    m_engine->load(QUrl("qrc:/main.qml"));
}

void DisplaySession::shutdown()
{

}

void DisplaySession::saveLogs(const QUrl &logUrl)
{
    auto localUrl = logUrl.toLocalFile();

    QFile logOutputFile(localUrl);
    if (!logOutputFile.open(QIODevice::WriteOnly))
    {
        addLogLine(QString("ERROR: Failed to save the logs to ""%1""!").arg(localUrl));
    }
    else
    {
        logOutputFile.write(m_logMessages.toUtf8());
    }
}

void DisplaySession::clearLogs()
{
    setLogMessages("");
}

QString DisplaySession::logMessages() const
{
    return m_logMessages;
}

void DisplaySession::setLogMessages(const QString &newLogMessages)
{
    if (m_logMessages == newLogMessages)
        return;
    m_logMessages = newLogMessages;
    emit logMessagesChanged();
}

void DisplaySession::addLogLine(const QString &newLine)
{
    m_logMessages.append(newLine);
    m_logMessages.append('\n');
    emit logMessagesChanged();
}
