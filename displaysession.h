#ifndef DISPLAYSESSION_H
#define DISPLAYSESSION_H

#include <QObject>

class QQmlApplicationEngine;
class DisplaySession : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString logMessages READ logMessages WRITE setLogMessages NOTIFY logMessagesChanged FINAL)
public:
    explicit DisplaySession(QObject *parent = nullptr);
    virtual ~DisplaySession();

    QString logMessages() const;
    void setLogMessages(const QString &newLogMessages);
    void addLogLine(const QString &newLine);

public slots:
    void start();
    void shutdown();

    void saveLogs(const QUrl &logUrl);
    void clearLogs();

signals:
    void logMessagesChanged();

private:        
    QQmlApplicationEngine *m_engine;
    QString m_logMessages;
};

#endif // DISPLAYSESSION_H
