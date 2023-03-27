QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    drawingcanvas.cpp \
    layerbutton.cpp \
    main.cpp \
    editor.cpp \
    mainworkspace.cpp \
    palettepushbutton.cpp \
    sequence.cpp \
    visibilitybox.cpp

HEADERS += \
    drawingcanvas.h \
    editor.h \
    layerbutton.h \
    mainworkspace.h \
    palettepushbutton.h \
    sequence.h \
    visibilitybox.h

FORMS += \
    editor.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
