#include "transactionentry.h"
#include <QTextStream>
#include <QDebug>
#include <QMetaObject>
#include <QMetaProperty>
#include <QRegularExpression>
#include <QDateTime>

TransactionEntry::TransactionEntry(QObject *parent)
    : QObject{parent},
    m_lineSize{-1},
    m_linesPerEntry{-1},
    m_currentLine{0}
{

}

bool TransactionEntry::transactionComplete() const
{
    if (m_linesPerEntry == -1 || m_currentLine == -1)
    {
        return false;
    }
    return m_currentLine == m_linesPerEntry;
}

bool TransactionEntry::writeHeaders(QTextStream &output) const
{
    output << "Date,Description,Amount\r\n";
    return true;
}

bool TransactionEntry::writeToOutput(QTextStream &output) const
{
    return false;
}

bool TransactionEntry::parseHeaderTokens(const int headerLine, const QStringList &tokens)
{
    if (m_lineSize == -1)
    {
        // Line size has not been determined yet
        m_lineSize = tokens.size();
    }
    else if (m_lineSize != tokens.size())
    {
        qCritical() << QString("ERROR: The header line %1 contains %2 entries, but %3 are expected!").arg(QString::number(headerLine), QString::number(tokens.size()), QString::number(m_lineSize));
        return false;
    }
    for (int index = 0; index < tokens.size(); ++index)
    {
        const auto token = tokens.at(index);
        if (token.startsWith('!') || token.isEmpty())
        {
            qInfo() << QString("Skipping the header token: \"%1\".").arg(token);
            continue;
        }
        else
        {
            const auto calculatedIndex = index + (headerLine * m_lineSize);
            m_indexToPropertyKeys[calculatedIndex] = token.toLower();
            qInfo() << QString("Found the header entry \"%1\" at line index %2. Absolute index: %3").arg(token.toLower(), QString::number(index), QString::number(calculatedIndex));
        }
    }

    // Record another line for each entry
    m_linesPerEntry++;

    return true;
}

bool TransactionEntry::parseLineTokens(const QStringList &tokens)
{
    // Check the line has the correct number of tokens
    if (m_lineSize != tokens.size())
    {
        qCritical() << QString("ERROR: The line %1 contains %2 entries, but %3 are expected!").arg(QString::number(m_currentLine), QString::number(tokens.size()), QString::number(m_lineSize));
        return false;
    }

    bool success = true;

    const auto metaObj = this->metaObject();
    // Parse the tokens
    for (int index = 0; index < tokens.size(); ++index)
    {
        const auto calculatedIndex = index + (m_currentLine * m_lineSize);
        if (!m_indexToPropertyKeys.contains(calculatedIndex))
        {
            qCritical() << QString("The Index to Key lookup does not contain the calculated key %1 for entry line %2, index %3").arg(QString::number(calculatedIndex), QString::number(m_currentLine), QString::number(index));
            continue;
        }
        const auto propertySpecificName = m_indexToPropertyKeys.value(calculatedIndex);
        const auto propertyKey = QString("%1Value").arg(propertySpecificName);

        // Attempt to set the property for this object
        const int propertyIndex = metaObj->indexOfProperty(propertyKey.toStdString().c_str());
        if (propertyIndex == -1)
        {
            // Some properties we dont care about
            qInfo() << "Could not find a property for entry: " << propertyKey;
            continue;
        }
        else
        {
            // If we found a property index, make sure the actual property is valid.
            const auto property = metaObj->property(propertyIndex);
            if (!property.isValid())
            {
                qCritical() << "Invalid Meta Property found for: " << propertyKey;
                success = false;
                continue;
            }
            else
            {
                // Finally set the value to the token
                const auto token = convertToUkDate(tokens.at(index));
                if (!this->setProperty(propertyKey.toStdString().c_str(), token))
                {
                    qCritical() << "Failed to write a value to the property: " << propertyKey;
                }
            }
        }
    }

    // Record another line read
    m_currentLine++;
    return success;
}

void TransactionEntry::clearData()
{
    m_currentLine = 0;

    setTrnsidValue(QString());
    setTimestampValue(QString());
    setTrnstypeValue(QString());
    setDateValue(QString());
    setNameValue(QString());
    setClassValue(QString());
    setAmountValue(QString());
    setDocnumValue(QString());
    setMemoValue(QString());
    setSplidValue(QString());
    setAccntValue(QString());
}

QString TransactionEntry::trnsidValue() const
{
    return m_trnsidValue;
}

void TransactionEntry::setTrnsidValue(const QString &newTrnsidValue)
{
    if (m_trnsidValue == newTrnsidValue)
        return;
    m_trnsidValue = newTrnsidValue;
    emit trnsidValueChanged();
}

QString TransactionEntry::timestampValue() const
{
    return m_timestampValue;
}

void TransactionEntry::setTimestampValue(const QString &newTimestampValue)
{
    if (m_timestampValue == newTimestampValue)
        return;
    m_timestampValue = newTimestampValue;
    emit timestampValueChanged();
}

QString TransactionEntry::trnstypeValue() const
{
    return m_trnstypeValue;
}

void TransactionEntry::setTrnstypeValue(const QString &newTrnstypeValue)
{
    if (m_trnstypeValue == newTrnstypeValue)
        return;
    m_trnstypeValue = newTrnstypeValue;
    emit trnstypeValueChanged();
}

QString TransactionEntry::dateValue() const
{
    return m_dateValue;
}

void TransactionEntry::setDateValue(const QString &newDateValue)
{
    if (m_dateValue == newDateValue)
        return;
    m_dateValue = newDateValue;
    emit dateValueChanged();
}

QString TransactionEntry::nameValue() const
{
    return m_nameValue;
}

void TransactionEntry::setNameValue(const QString &newNameValue)
{
    if (m_nameValue == newNameValue)
        return;
    m_nameValue = newNameValue;
    emit nameValueChanged();
}

QString TransactionEntry::classValue() const
{
    return m_classValue;
}

void TransactionEntry::setClassValue(const QString &newClassValue)
{
    if (m_classValue == newClassValue)
        return;
    m_classValue = newClassValue;
    emit classValueChanged();
}

QString TransactionEntry::amountValue() const
{
    return m_amountValue;
}

void TransactionEntry::setAmountValue(const QString &newAmountValue)
{
    if (m_amountValue == newAmountValue)
        return;
    m_amountValue = newAmountValue;
    emit amountValueChanged();
}

QString TransactionEntry::docnumValue() const
{
    return m_docnumValue;
}

void TransactionEntry::setDocnumValue(const QString &newDocnumValue)
{
    if (m_docnumValue == newDocnumValue)
        return;
    m_docnumValue = newDocnumValue;
    emit docnumValueChanged();
}

QString TransactionEntry::memoValue() const
{
    return m_memoValue;
}

void TransactionEntry::setMemoValue(const QString &newMemoValue)
{
    if (m_memoValue == newMemoValue)
        return;
    m_memoValue = newMemoValue;
    emit memoValueChanged();
}

QString TransactionEntry::splidValue() const
{
    return m_splidValue;
}

void TransactionEntry::setSplidValue(const QString &newSplidValue)
{
    if (m_splidValue == newSplidValue)
        return;
    m_splidValue = newSplidValue;
    emit splidValueChanged();
}

QString TransactionEntry::accntValue() const
{
    return m_accntValue;
}

void TransactionEntry::setAccntValue(const QString &newAccntValue)
{
    if (m_accntValue == newAccntValue)
        return;
    m_accntValue = newAccntValue;
    emit accntValueChanged();
}

QString TransactionEntry::convertToUkDate(const QString &inputDate)
{
    QString result = inputDate;
    // Try to match the regular expression in case it is a two digit year
    QString tempTok = inputDate;
    auto regExp = QRegularExpression("\\b\\d{1,2}[-/\\.]\\d{1,2}[-/\\.]\\d{2}\\b");
    auto matchResult = regExp.match(inputDate);
    if (matchResult.hasMatch())
    {
        tempTok.insert(tempTok.size() - 2, "20");
        qInfo() << QString("INFO: Found a two digit year ""%1"". Converting to ""%2""").arg(inputDate, tempTok);
    }

    const auto dtObj = QDateTime::fromString(tempTok, "M/d/yyyy");
    if (dtObj.isValid())
    {
        // Valid date found, change to UK format.
        auto prevValue = result;
        result = dtObj.toString("dd/MM/yyyy");
        qDebug() << QString("Found a valid date string: %1, converting to: %2").arg(prevValue, result);
    }
    return result;
}

bool TransactionEntry::isInvoice() const
{
    return trnstypeValue().compare("INVOICE", Qt::CaseInsensitive);
}
