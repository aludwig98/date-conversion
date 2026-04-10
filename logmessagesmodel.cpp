#include <logmessagesmodel.h>
#include <QIODevice>
#include <QUrl>
#include <QFile>

LogMessagesModel::LogMessagesModel(QObject *parent)
    : QObjectModelTemplate<LogMessageObject>{parent}
{

}

bool LogMessagesModel::saveToFile(const QUrl &outputUrl)
{
    auto localUrl = outputUrl.toLocalFile();

    QFile logOutputFile(localUrl);
    if (!logOutputFile.open(QIODevice::WriteOnly))
    {
        this->appendElement(new LogMessageObject(QString("ERROR: Failed to save the logs to ""%1""!").arg(localUrl), this));
        return false;
    }
    else
    {
        for (const auto &element : std::as_const(elements_))
        {
            logOutputFile.write((element->text() + QStringLiteral("\n")).toUtf8());
        }
    }
    return true;
}

void LogMessagesModel::addLogMessage(const QString &text)
{
    appendElement(new LogMessageObject(text, this));
}
