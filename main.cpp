#include <QGuiApplication>
#include <QTimer>
#include <displaysession.h>

static std::unique_ptr<DisplaySession> m_displaySession;

void logToFile(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    emit m_displaySession->addLogLine(qFormatLogMessage(type, context, msg));
}

int main(int argc, char *argv[])
{
    QGuiApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QGuiApplication::setAttribute(Qt::AA_Use96Dpi);

    QGuiApplication a(argc, argv);

    a.setOrganizationName(QStringLiteral("Andrew Ludwig"));
    a.setOrganizationDomain(QStringLiteral("https://github.com/aludwig98"));
    a.setApplicationDisplayName(QStringLiteral("Date Conversion Tool v") + APP_VERSION);
    a.setApplicationName(QStringLiteral("Date Conversion Tool"));
    a.setApplicationVersion(APP_VERSION);

    m_displaySession = std::make_unique<DisplaySession>();
    QObject::connect(&a, &QGuiApplication::aboutToQuit,
                     &a, [&] () {
        qInstallMessageHandler(nullptr);
        m_displaySession->shutdown();
        m_displaySession.release();
    });

    qInstallMessageHandler(logToFile);

    // Kick off the application with the timer.
    QTimer::singleShot(0, m_displaySession.get(), &DisplaySession::start);

    return a.exec();
}
