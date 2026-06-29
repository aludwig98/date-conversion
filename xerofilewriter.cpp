#include "xerofilewriter.h"

#include <QDebug>
#include <QDir>

XeroFileWriter::XeroFileWriter(const int entriesPerFile, const QString& outputDirectory, QObject *parent)
    : QObject{parent},
    m_outputDirectory{outputDirectory},
    m_recordsPerFile{entriesPerFile},
    m_recordsWrittenToCurrentFile{0},
    m_writtenFileCount{1}
{

}

XeroFileWriter::~XeroFileWriter()
{
    close();
}

bool XeroFileWriter::writeLine(const QString &line)
{
    if (m_recordsWrittenToCurrentFile == m_recordsPerFile)
    {
        // Close the current file
        close();
    }
    if (!m_currentFile.isOpen())
    {
        QDir outputDir(m_outputDirectory);
        if (!outputDir.mkpath(m_outputDirectory))
        {
            qCritical() << "ERROR: Failed to make the Xero output directory: " << m_outputDirectory;
            return false;
        }
        m_currentFile.setFileName(outputDir.absoluteFilePath(QString("xero_output_%1.csv").arg(m_writtenFileCount++)));
        if (!m_currentFile.open(QIODevice::WriteOnly))
        {
            qCritical() << "ERROR: Failed to open the Xero output file for writing: " << m_currentFile.fileName();
            return false;
        }
        m_outputStream.setDevice(&m_currentFile);

        // Write the header
        m_outputStream << "*ContactName," \
                          "EmailAddress," \
                          "POAddressLine1," \
                          "POAddressLine2," \
                          "POAddressLine3," \
                          "POAddressLine4," \
                          "POCity," \
                          "PORegion," \
                          "POPostalCode," \
                          "POCountry," \
                          "*InvoiceNumber," \
                          "Reference," \
                          "*InvoiceDate," \
                          "*DueDate," \
                          "Total," \
                          "InventoryItemCode," \
                          "*Description," \
                          "*Quantity," \
                          "*UnitAmount," \
                          "Discount," \
                          "*AccountCode," \
                          "*TaxType," \
                          "TaxAmount," \
                          "TrackingName1," \
                          "TrackingOption1," \
                          "TrackingName2," \
                          "TrackingOption2," \
                          "Currency," \
                          "BrandingTheme," \
                          "\r\n";
    }

    m_outputStream << line << "\r\n";
    m_recordsWrittenToCurrentFile++;

    return true;
}

bool XeroFileWriter::cleanPreviousFiles()
{
    bool result = true;
    QDir outputDir(m_outputDirectory);
    // Clear all previous files in the directory with the same naming convention
    for (const auto& entryName: outputDir.entryList({"xero_output*.csv"}, QDir::Files))
    {
        QFile oldFile(outputDir.absoluteFilePath(entryName));
        if (oldFile.exists() && !oldFile.remove())
        {
            qCritical() << "ERROR: Failed to remove the old file: " << outputDir.absoluteFilePath(entryName);
            result = false;
        }
    }
    return result;
}

bool XeroFileWriter::close()
{
    if (m_outputStream.device() && m_outputStream.device()->isOpen())
    {
        m_outputStream.device()->close();
    }
    m_recordsWrittenToCurrentFile = 0;
    return true;
}
