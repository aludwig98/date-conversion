#include "fileprocessingthread.h"
#include "transactionentry.h"
#include "qmath.h"
#include <QFileInfo>
#include <QDir>
#include <QDebug>
#include <QRegularExpression>
#include <QDateTime>
#include <QTextStream>
#include <QThread>

inline constexpr int RECALCULATE_VALUE = 25;

FileProcessingThread::FileProcessingThread(QObject *parent)
    : QObject{parent}
{}

void FileProcessingThread::parseFiles(const QString &input, const QString &output, const QChar &delimiter)
{
    m_delimiter = delimiter;
    emit percentCompleteChanged(0);

    QFileInfo fi(input);
    if (fi.isDir())
    {
        // Process all files in the directory
        QDir rootDirectory(input);
        for (const auto &entry : rootDirectory.entryList({"*.txt", "*.csv"}, QDir::Files))
        {
            QFileInfo entryFi(entry);
            processFile(QString("%1%2%3").arg(input, QDir::separator(), entry), QString("%1%2%3_uk_dates.%4").arg(output, QDir::separator(), entryFi.fileName(), entryFi.suffix()));
        }
    }
    else if (fi.isFile())
    {
        processFile(input, output);
    }
}

bool FileProcessingThread::processFile(const QString &input, const QString &output)
{
    if (!QFileInfo::exists(input))
    {
        qCritical() << QString("ERROR: The input file ""%1"" does not exist! Unable to parse the file for date conversion.").arg(input);
        return false;
    }

    QFile inputFile(input);
    if (!inputFile.open(QIODevice::ReadOnly))
    {
        qCritical() << QString("ERROR: Failed to open the input file ""%1"" for reading!").arg(input);
        return false;
    }
    qint64 totalSize = inputFile.size();

    QFile outputFile(output);
    if (!outputFile.open(QIODevice::WriteOnly))
    {
        qCritical() << QString("ERROR: Failed to open the output file ""%1"" for writing!").arg(output);
        return false;
    }
    qInfo() << QString("INFO: Processing the file ""%1"" to the output ""%2""").arg(input, output);

    QTextStream inputStream(&inputFile);
    QTextStream outputStream(&outputFile);

    int computeCount = 0;
    int lastPercent = 0;
    int currentLine = 0;
    while (!inputStream.atEnd())
    {
        currentLine++;
        if (++computeCount == RECALCULATE_VALUE)
        {
            // Recalculate the percent complete.
            computeCount = 0;

            const auto percentCompl = static_cast<int>(qCeil((static_cast<double>(inputStream.pos()) / totalSize) * 100));
            if (percentCompl != lastPercent)
            {
                lastPercent = percentCompl;
                qDebug() << "Percent complete: " << inputStream.pos() << totalSize << percentCompl;
                emit percentCompleteChanged(percentCompl);
            }
        }
        QString line = inputStream.readLine();
        if (line.startsWith('!') || line.trimmed().isEmpty())
        {
            // This is a comment line and can be written directly to the output OR
            // An empty lines can go straight to the output
            // NOTE: readLine() strips the trailing new line characters.
            outputStream << line << "\r\n";
        }
        else
        {
            auto tokens = tokenizeLine(line, m_delimiter);
            for (auto &token : tokens)
            {
                // Try to match the regular expression in case it is a two digit year
                QString tempTok = token;
                auto regExp = QRegularExpression("\\b\\d{1,2}[-/\\.]\\d{1,2}[-/\\.]\\d{2}\\b");
                auto matchResult = regExp.match(token);
                if (matchResult.hasMatch())
                {
                    tempTok.insert(tempTok.size() - 2, "20");
                    qInfo() << QString("INFO: Line %1, Found a two digit year ""%2"". Converting to ""%3""").arg(QString::number(currentLine), token, tempTok);
                }

                const auto dtObj = QDateTime::fromString(tempTok, "M/d/yyyy");
                if (dtObj.isValid())
                {
                    // Valid date found, change to UK format.
                    auto prevValue = token;
                    token = dtObj.toString("dd/MM/yyyy");
                    qDebug() << QString("INFO: Line %1, Found a valid date string: %2, converting to: %3").arg(QString::number(currentLine), prevValue, token);
                }
            }
            outputStream << tokens.join(m_delimiter) << "\r\n";
        }
    }
    emit percentCompleteChanged(100);
    emit fileProcessingComplete();

    return true;
}

QStringList FileProcessingThread::tokenizeLine(QString line, const QChar &delimiter) const
{
    QStringList tokens;
    bool inQuotes = false;
    bool quoteCanBeEscaped = false;
    QString token;

    QTextStream lineStream(&line, QIODevice::ReadOnly);
    while (!lineStream.atEnd())
    {
        QChar currentChar;
        lineStream >> currentChar;
        if (currentChar == delimiter && !inQuotes)
        {
            tokens << token;
            token.clear();
        }
        else if (currentChar == '"')
        {
            if (quoteCanBeEscaped)
            {
                // This quote was escaped
                quoteCanBeEscaped = false;
            }
            else
            {
                inQuotes = !inQuotes;
            }
            token += currentChar;
        }
        else
        {
            // Any other character
            token += currentChar;
        }

    }
    if (lineStream.atEnd())
    {
        tokens << token;
    }
    return tokens;
}
