#ifndef TRANSACTIONENTRY_H
#define TRANSACTIONENTRY_H

#include <QObject>
#include <QHash>

class QTextStream;
class TransactionEntry : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString trnsidValue READ trnsidValue WRITE setTrnsidValue NOTIFY trnsidValueChanged FINAL)
    Q_PROPERTY(QString timestampValue READ timestampValue WRITE setTimestampValue NOTIFY timestampValueChanged FINAL)
    Q_PROPERTY(QString trnstypeValue READ trnstypeValue WRITE setTrnstypeValue NOTIFY trnstypeValueChanged FINAL)
    Q_PROPERTY(QString dateValue READ dateValue WRITE setDateValue NOTIFY dateValueChanged FINAL)
    Q_PROPERTY(QString nameValue READ nameValue WRITE setNameValue NOTIFY nameValueChanged FINAL)
    Q_PROPERTY(QString classValue READ classValue WRITE setClassValue NOTIFY classValueChanged FINAL)
    Q_PROPERTY(QString amountValue READ amountValue WRITE setAmountValue NOTIFY amountValueChanged FINAL)
    Q_PROPERTY(QString docnumValue READ docnumValue WRITE setDocnumValue NOTIFY docnumValueChanged FINAL)
    Q_PROPERTY(QString memoValue READ memoValue WRITE setMemoValue NOTIFY memoValueChanged FINAL)
    Q_PROPERTY(QString splidValue READ splidValue WRITE setSplidValue NOTIFY splidValueChanged FINAL)
    Q_PROPERTY(QString accntValue READ accntValue WRITE setAccntValue NOTIFY accntValueChanged FINAL)
public:
    explicit TransactionEntry(QObject *parent = nullptr);
    TransactionEntry(const TransactionEntry &) = delete;
    TransactionEntry(TransactionEntry &&) = delete;
    TransactionEntry &operator=(const TransactionEntry &) = delete;
    TransactionEntry &operator=(TransactionEntry &&) = delete;

    bool transactionComplete() const;
    bool writeHeaders(QTextStream &output) const;
    bool writeToOutput(QTextStream &output) const;
    bool parseHeaderTokens(const int headerLine, const QStringList &tokens);
    bool parseLineTokens(const QStringList &tokens);
    void clearData();

    QString trnsidValue() const;
    void setTrnsidValue(const QString &newTrnsidValue);
    QString timestampValue() const;
    void setTimestampValue(const QString &newTimestampValue);
    QString trnstypeValue() const;
    void setTrnstypeValue(const QString &newTrnstypeValue);
    QString dateValue() const;
    void setDateValue(const QString &newDateValue);
    QString nameValue() const;
    void setNameValue(const QString &newNameValue);
    QString classValue() const;
    void setClassValue(const QString &newClassValue);
    QString amountValue() const;
    void setAmountValue(const QString &newAmountValue);
    QString docnumValue() const;
    void setDocnumValue(const QString &newDocnumValue);
    QString memoValue() const;
    void setMemoValue(const QString &newMemoValue);
    QString splidValue() const;
    void setSplidValue(const QString &newSplidValue);
    QString accntValue() const;
    void setAccntValue(const QString &newAccntValue);

signals:
    void trnsidValueChanged();
    void timestampValueChanged();
    void trnstypeValueChanged();
    void dateValueChanged();
    void nameValueChanged();
    void classValueChanged();
    void amountValueChanged();
    void docnumValueChanged();
    void memoValueChanged();
    void splidValueChanged();
    void accntValueChanged();

private:
    static QString convertToUkDate(const QString &inputDate);
    bool isInvoice() const;

    QString m_trnsidValue;
    QString m_timestampValue;
    QString m_trnstypeValue;
    QString m_dateValue;
    QString m_nameValue;
    QString m_classValue;
    QString m_amountValue;
    QString m_docnumValue;
    QString m_memoValue;
    QString m_splidValue;
    QString m_accntValue;

    QHash<int, QString> m_indexToPropertyKeys;
    int m_lineSize;
    int m_linesPerEntry;
    int m_currentLine;
};

#endif // TRANSACTIONENTRY_H
