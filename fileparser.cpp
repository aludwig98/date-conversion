#include <fileparser.h>
#include <QDebug>
#include <QFileInfo>

FileParser::FileParser(QObject *parent) :
    QObject{parent},
    m_percentComplete(0),
    m_threadedProcessor{new FileProcessingThread()},
    m_processingThread{new QThread(this)},
    m_busy{false},
    m_generateXeroOutput{true}
{
    m_threadedProcessor->moveToThread(m_processingThread);
    m_processingThread->start();

    bool ok = QObject::connect(this, &FileParser::startFileProcessing,
                     m_threadedProcessor, &FileProcessingThread::parseFiles);
    Q_ASSERT(ok);
    ok = QObject::connect(this, &FileParser::recordsPerXeroFileChanged,
                          m_threadedProcessor, &FileProcessingThread::setRecordsPerXeroFile);
    Q_ASSERT(ok);
    ok = QObject::connect(m_threadedProcessor, &FileProcessingThread::percentCompleteChanged,
                          this, &FileParser::setPercentComplete);
    Q_ASSERT(ok);
    ok = QObject::connect(m_threadedProcessor, &FileProcessingThread::fileProcessingComplete,
                          this, [&]() {
        this->setBusy(false);
    });
}

FileParser::~FileParser()
{
    m_processingThread->quit();
    m_processingThread->wait(1000);
}

QUrl FileParser::inputUrl() const
{
    return m_inputUrl;
}

void FileParser::setInputUrl(const QUrl &newInputUrl)
{
    if (m_inputUrl == newInputUrl)
        return;
    m_inputUrl = newInputUrl;
    emit inputUrlChanged();
}

QUrl FileParser::outputUrl() const
{
    return m_outputUrl;
}

void FileParser::setOutputUrl(const QUrl &newOutputUrl)
{
    if (m_outputUrl == newOutputUrl)
        return;
    m_outputUrl = newOutputUrl;
    emit outputUrlChanged();
}

void FileParser::parseFiles(const QString &input, const QString &output)
{
    qDebug() << "Current delimiter set to: " << m_delimiter;
    qDebug() << "Preparing to parse: " << input;
    qDebug() << "Will output to: " << output;

    setBusy(true);
    emit startFileProcessing(input, output, delimiter(), generateXeroOutput());
}

bool FileParser::fileExists(const QString &filePath) const
{
    return QFileInfo::exists(filePath);
}

void FileParser::reset()
{
    setPercentComplete(0);
}

QChar FileParser::delimiter() const
{
    return m_delimiter;
}

void FileParser::setDelimiter(const QChar &newDelimiter)
{
    if (m_delimiter == newDelimiter)
        return;
    m_delimiter = newDelimiter;
    qDebug() << "Delimiter set to: " << m_delimiter;
    emit delimiterChanged();
}

int FileParser::percentComplete() const
{
    return m_percentComplete;
}

void FileParser::setPercentComplete(int newPercentComplete)
{
    if (m_percentComplete == newPercentComplete)
        return;
    m_percentComplete = newPercentComplete;
    emit percentCompleteChanged();
}

bool FileParser::busy() const
{
    return m_busy;
}

void FileParser::setBusy(bool newBusy)
{
    if (m_busy == newBusy)
        return;
    m_busy = newBusy;
    emit busyChanged();
}

bool FileParser::generateXeroOutput() const
{
    return m_generateXeroOutput;
}

void FileParser::setGenerateXeroOutput(bool newGenerateXeroOutput)
{
    qDebug() << "Setting Xero output to: " << newGenerateXeroOutput;
    if (m_generateXeroOutput == newGenerateXeroOutput)
        return;
    m_generateXeroOutput = newGenerateXeroOutput;
    emit generateXeroOutputChanged();
}

int FileParser::recordsPerXeroFile() const
{
    return m_recordsPerXeroFile;
}

void FileParser::setRecordsPerXeroFile(int newRecordsPerXeroFile)
{
    if (m_recordsPerXeroFile == newRecordsPerXeroFile)
        return;
    m_recordsPerXeroFile = newRecordsPerXeroFile;
    qDebug() << "Setting records per xero file to: " << newRecordsPerXeroFile;
    emit recordsPerXeroFileChanged(m_recordsPerXeroFile);
}
