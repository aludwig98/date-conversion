#ifndef FILEPROCESSINGTHREAD_H
#define FILEPROCESSINGTHREAD_H

#include <QObject>

class FileProcessingThread : public QObject
{
    Q_OBJECT
public:
    explicit FileProcessingThread(QObject *parent = nullptr);

public slots:
    void parseFiles(const QString &input, const QString &output, const QChar &delimiter);

signals:
    void percentCompleteChanged(int percentComplete);
    void fileProcessingComplete();

private:
    bool processFile(const QString &input, const QString &output);
    QStringList tokenizeLine(QString line, const QChar &delimiter) const;

    QChar m_delimiter;
};

#endif // FILEPROCESSINGTHREAD_H
