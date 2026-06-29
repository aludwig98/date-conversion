#ifndef FILEPARSER_H
#define FILEPARSER_H

#include <QObject>
#include <QtQml>
#include <QThread>
#include <fileprocessingthread.h>

class FileParser : public QObject
{
    Q_OBJECT

    QML_ELEMENT

    Q_PROPERTY(QUrl inputUrl READ inputUrl WRITE setInputUrl NOTIFY inputUrlChanged FINAL)
    Q_PROPERTY(QUrl outputUrl READ outputUrl WRITE setOutputUrl NOTIFY outputUrlChanged FINAL)
    Q_PROPERTY(QChar delimiter READ delimiter WRITE setDelimiter NOTIFY delimiterChanged FINAL)
    Q_PROPERTY(int percentComplete READ percentComplete WRITE setPercentComplete NOTIFY percentCompleteChanged FINAL)
    Q_PROPERTY(bool busy READ busy WRITE setBusy NOTIFY busyChanged FINAL)
    Q_PROPERTY(bool generateXeroOutput READ generateXeroOutput WRITE setGenerateXeroOutput NOTIFY generateXeroOutputChanged FINAL)
    Q_PROPERTY(int recordsPerXeroFile READ recordsPerXeroFile WRITE setRecordsPerXeroFile NOTIFY recordsPerXeroFileChanged FINAL)
public:
    explicit FileParser(QObject *parent = nullptr);
    virtual ~FileParser();

    QUrl inputUrl() const;
    void setInputUrl(const QUrl &newInputUrl);
    QUrl outputUrl() const;
    void setOutputUrl(const QUrl &newOutputUrl);

    Q_INVOKABLE void parseFiles(const QString &input, const QString &output);
    Q_INVOKABLE bool fileExists(const QString &filePath) const;
    Q_INVOKABLE void reset();

    QChar delimiter() const;
    void setDelimiter(const QChar &newDelimiter);
    int percentComplete() const;    
    bool busy() const;
    void setBusy(bool newBusy);    
    bool generateXeroOutput() const;
    void setGenerateXeroOutput(bool newGenerateXeroOutput);
    int recordsPerXeroFile() const;
    void setRecordsPerXeroFile(int newRecordsPerXeroFile);

private slots:
    void setPercentComplete(int newPercentComplete);

signals:
    void inputUrlChanged();
    void outputUrlChanged();
    void delimiterChanged();
    void percentCompleteChanged();
    void startFileProcessing(const QString &input, const QString &output, const QChar &delimiter, const bool generateXeroOutput);
    void busyChanged();    
    void generateXeroOutputChanged();
    void recordsPerXeroFileChanged(int records);

private:
    QUrl m_inputUrl;
    QUrl m_outputUrl;
    QChar m_delimiter;
    int m_percentComplete;
    FileProcessingThread *m_threadedProcessor;
    QThread *m_processingThread;
    bool m_busy;
    bool m_generateXeroOutput;
    int m_recordsPerXeroFile;
};

#endif // FILEPARSER_H
