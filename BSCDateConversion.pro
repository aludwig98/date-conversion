QT = core gui quick

CONFIG += c++17 qmltypes

VERSION = 1.0.1

DEFINES += APP_VERSION='\\"$$VERSION\\"'

QML_IMPORT_NAME = FileParse.Modules
QML_IMPORT_MAJOR_VERSION = 1

SOURCES += \
        displaysession.cpp \
        fileparser.cpp \
        fileprocessingthread.cpp \
        logmessageobject.cpp \
        logmessagesmodel.cpp \
        main.cpp \
        qabstractmodelbase.cpp \
        transactionentry.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    displaysession.h \
    fileparser.h \
    fileprocessingthread.h \
    logmessageobject.h \
    logmessagesmodel.h \
    qabstractmodelbase.h \
    qobjectmodeltemplate.h \
    transactionentry.h

RESOURCES += \
    resources.qrc
