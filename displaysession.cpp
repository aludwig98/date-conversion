#include <displaysession.h>
#include <logmessagesmodel.h>
#include <logmessageobject.h>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QFile>

DisplaySession::DisplaySession(QObject *parent)
    : QObject{parent},
    m_engine{new QQmlApplicationEngine(this)},
    m_logMsgModel{new LogMessagesModel(this)}
{
    m_engine->rootContext()->setContextObject(this);
    m_engine->rootContext()->setContextProperty("LogMessageModel", m_logMsgModel);

    bool ok = QObject::connect(this, &DisplaySession::addLogLine,
                               m_logMsgModel, &LogMessagesModel::addLogMessage);
    Q_ASSERT(ok);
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
    m_logMsgModel->saveToFile(logUrl);
}

void DisplaySession::clearLogs()
{
    m_logMsgModel->removeAll();
}
