#ifndef XEROFILEWRITER_H
#define XEROFILEWRITER_H

#include <QObject>
#include <QTextStream>
#include <QFile>

class XeroFileWriter : public QObject
{
    Q_OBJECT
public:
    explicit XeroFileWriter(const int entriesPerFile, const QString &outputDirectory, QObject *parent = nullptr);
    virtual ~XeroFileWriter();

    bool writeLine(const QString& line);
    bool cleanPreviousFiles();

    bool close();

private:
    QString m_outputDirectory;
    int m_recordsPerFile;
    int m_recordsWrittenToCurrentFile;
    int m_writtenFileCount;
    QFile m_currentFile;
    QTextStream m_outputStream;
};

#endif // XEROFILEWRITER_H
