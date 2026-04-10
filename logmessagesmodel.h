#ifndef LOGMESSAGESMODEL_H
#define LOGMESSAGESMODEL_H

#include "qobjectmodeltemplate.h"
#include "logmessageobject.h"

class LogMessagesModel : public QObjectModelTemplate<LogMessageObject>
{
    Q_OBJECT
public:
    explicit LogMessagesModel(QObject *parent = nullptr);

    bool saveToFile(const QUrl &outputUrl);

public slots:
    void addLogMessage(const QString &text);
};

#endif // LOGMESSAGESMODEL_H
