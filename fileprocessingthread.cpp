#include "fileprocessingthread.h"
#include "transactionentry.h"
#include "qmath.h"
#include "xerofilewriter.h"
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

void FileProcessingThread::parseFiles(const QString &input, const QString &output, const QChar &delimiter, const bool generateXeroOutput)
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

            if (generateXeroOutput)
            {
                QFileInfo outFi(output);
                // Create the file
                const bool result = createXeroFormattedFile(input, QString("%1%2Xero_Formatted_Output").arg(outFi.absolutePath(), QDir::separator()));
                qDebug() << "Xero file generation has " << (result ? "succeeded" : "failed");
            }
        }
    }
    else if (fi.isFile())
    {
        processFile(input, output);

        if (generateXeroOutput)
        {
            QFileInfo outFi(output);
            // Create the file
            const bool result = createXeroFormattedFile(output, QString("%1%2Xero_Formatted_Output").arg(outFi.absolutePath(), QDir::separator()));
            qDebug() << "Xero file generation has " << (result ? "succeeded" : "failed");
        }
    }
}

void FileProcessingThread::setRecordsPerXeroFile(const int recordCount)
{
    m_recordsPerXeroFile = recordCount;
    qDebug() << "INFO: Updated the records per Xero file to " << recordCount << " in the threaded file processor.";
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

bool FileProcessingThread::createXeroFormattedFile(const QString &inputFilePath, const QDir &outputDir)
{
    // Ensure the input file exists.
    QFile inputFile(inputFilePath);
    if (!inputFile.exists())
    {
        qCritical() << "ERROR: Unable to generate the Xero output because the input file does not exist! Input file: " << inputFilePath;
        return false;
    }
    else if (!inputFile.open(QIODevice::ReadOnly))
    {
        qCritical() << "ERROR: Unable to generate the Xero output because the input file could not be opened for readin! Input file: " << inputFilePath;
        return false;
    }

    // Clean up all perviously translated files.
    XeroFileWriter xeroFileWriter(m_recordsPerXeroFile, outputDir.absolutePath());
    xeroFileWriter.cleanPreviousFiles();

    bool result = true;
    QFile outputFile;

    QTextStream inputStream(&inputFile);

    QHash<QString, int> trnsHeaderLookup;
    QHash<QString, int> splHeaderLookup;
    while (!inputStream.atEnd())
    {
        const QString line = inputStream.readLine();

        // Lines that are a comment or are empty can be skipped
        if (line.trimmed().isEmpty())
        {
            continue;
        }
        if (line.startsWith("!TRNS") || line.startsWith("!SPL"))
        {
            QHash<QString, int> *headerToPopulate = line.startsWith("!TRNS") ? &trnsHeaderLookup : &splHeaderLookup;
            const auto tokens = line.split(m_delimiter);
            for (int headerIndex = 0; headerIndex < tokens.size(); ++headerIndex)
            {
                headerToPopulate->insert(tokens.at(headerIndex).toUpper(), headerIndex);
            }
            // No further processing on this line
            continue;
        }
        else if (line.startsWith("!ENDTRNS"))
        {
            // Skip the end transaction
            continue;
        }


        // Each transaction should be three lines, and all are needed. At this point the TRNS line should be read in, now just read the other two and check
        if (line.startsWith("TRNS"))
        {
            QStringList splEntries;
            bool foundTransactionEnd = false;
            // Each transaction can be made up of one or more SPL's
            while (!inputStream.atEnd() && !foundTransactionEnd) {
                const auto possibleSpl = inputStream.readLine().trimmed();
                if (possibleSpl.startsWith("SPL"))
                {
                    splEntries << possibleSpl;
                }
                else if (possibleSpl.startsWith("ENDTRNS"))
                {
                    // Found the end of the transaction
                    foundTransactionEnd = true;
                }
                else if (!possibleSpl.trimmed().isEmpty())
                {
                    qCritical() << QString("ERROR: When parsing %1, the transaction %2 contained a non-empty invalid line: %3").arg(inputFilePath, line, possibleSpl);
                    result = false;
                    break;
                }
            }
            if (!foundTransactionEnd)
            {
                qCritical() << QString("ERROR: When parsing %1, no transaction end was found for the transaction %2").arg(inputFilePath, line);
                result = false;
                break;
            }
            const auto trnsTokens = line.split(m_delimiter);
            // Parse all of the splEntries
            for (const auto& splEntry : splEntries)
            {
                const auto splTokens = splEntry.split(m_delimiter);

                // All lines passed, now create the contents of the Xero record
                QStringList outputLineTokens;

                outputLineTokens << trnsTokens.at(trnsHeaderLookup.value("NAME")); // Xero: *ContactName

                // EmailAddress,POAddressLine1, POAddressLine2, POAddressLine3, POAddressLine4, POCity, PORegion, POPostalCode, POCountry are all not used so leave them as empty values
                outputLineTokens << "" << "" << "" << "" << "" << "" << "" << "" << "";

                outputLineTokens << trnsTokens.at(trnsHeaderLookup.value("DOCNUM")); // Xero: *InvoiceNumber

                outputLineTokens << QString("\"%1\"").arg(splTokens.at(splHeaderLookup.value("MEMO"))); // Xero: Reference

                outputLineTokens << splTokens.at(splHeaderLookup.value("DATE")); // Xero: *InvoiceDate

                outputLineTokens << ""; // Xero: *DueDate

                // Total and InventoryItemCode not used
                outputLineTokens << "" << "";

                outputLineTokens << splTokens.at(splHeaderLookup.value("CLASS")); // Xero: *Description

                // TODO: get quantity
                outputLineTokens << splTokens.at(splHeaderLookup.value("QNTY")); // Xero: *Quantity

                outputLineTokens << splTokens.at(splHeaderLookup.value("PRICE")); // Xero: *UnitAmount

                // Discount not used
                outputLineTokens << "";

                // If the transaction type is INVOICE, then the AccountCode is the second half of ACCNT
                const auto transactionType = splTokens.at(splHeaderLookup.value("TRNSTYPE"));
                if (transactionType.compare("INVOICE", Qt::CaseInsensitive) == 0)
                {
                    outputLineTokens << splTokens.at(splHeaderLookup.value("ACCNT")).split(':').first(); // Xero: *AccountCode
                }
                else
                {
                    outputLineTokens << ""; // Xero: *AccountCode
                }

                outputLineTokens << "taxable"; // Xero: *TaxType

                // TaxAmount, TrackingName1, TrackingOption1, TrackingName2, TrackingOption2, Currency, BrandingTheme are not used
                outputLineTokens << "" << "" << "" << "" << "" << "" << "";

                // Write the completed line to the output.
                xeroFileWriter.writeLine(outputLineTokens.join(","));
            }
        }
        else
        {
            qCritical() << QString("ERROR: When parsing %1, expected a transaction (TRNS) line but found a \"%2\" line instead").arg(inputFilePath, line);
            continue;
        }
    }

    return result;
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
