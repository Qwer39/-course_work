QT       += core gui widgets

TARGET = EnglishCards

TEMPLATE = app

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    addsetdialog.cpp \
    deletesetdialog.cpp \
    editdialog.cpp \
    editsetdialog.cpp \
    main.cpp \
    mainwindow.cpp \
    studydialog.cpp \
    swapdialog.cpp

HEADERS += \
    addsetdialog.h \
    deletesetdialog.h \
    editdialog.h \
    editsetdialog.h \
    mainwindow.h \
    studydialog.h \
    swapdialog.h

FORMS += \
    addsetdialog.ui \
    deletesetdialog.ui \
    editdialog.ui \
    editsetdialog.ui \
    mainwindow.ui \
    studydialog.ui \
    swapdialog.ui

TRANSLATIONS += \
    EnglishCards_ru_RU.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
