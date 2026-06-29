#ifndef FILEPROCESSINGTHREAD_H
#define FILEPROCESSINGTHREAD_H

#include <QObject>

class QDir;
class FileProcessingThread : public QObject
{
    Q_OBJECT
public:
    explicit FileProcessingThread(QObject *parent = nullptr);

public slots:
    void parseFiles(const QString &input, const QString &output, const QChar &delimiter, const bool generateXeroOutput);
    void setRecordsPerXeroFile(const int recordCount);

signals:
    void percentCompleteChanged(int percentComplete);
    void fileProcessingComplete();

private:
    bool processFile(const QString &input, const QString &output);
    bool createXeroFormattedFile(const QString& inputFilePath, const QDir& outputDir);
    QStringList tokenizeLine(QString line, const QChar &delimiter) const;

    QChar m_delimiter;
    int m_recordsPerXeroFile;
};

#endif // FILEPROCESSINGTHREAD_H
