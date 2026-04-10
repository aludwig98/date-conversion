#ifndef DISPLAYSESSION_H
#define DISPLAYSESSION_H

#include <QObject>

class QQmlApplicationEngine;
class LogMessagesModel;
class DisplaySession : public QObject
{
    Q_OBJECT

public:
    explicit DisplaySession(QObject *parent = nullptr);
    virtual ~DisplaySession();

signals:
    void addLogLine(const QString &newLine);

public slots:
    void start();
    void shutdown();

    void saveLogs(const QUrl &logUrl);
    void clearLogs();

private:        
    QQmlApplicationEngine *m_engine;
    LogMessagesModel *m_logMsgModel;
};

#endif // DISPLAYSESSION_H
