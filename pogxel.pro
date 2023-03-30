QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    colorselection.cpp \
    colorselectionform.cpp \
    drawingcanvas.cpp \
    layerbutton.cpp \
    layersform.cpp \
    main.cpp \
    editor.cpp \
    paletteform.cpp \
    palettepushbutton.cpp \
    sequence.cpp \
    timelineform.cpp \
    toolform.cpp \
    visibilitybox.cpp \
    mainworkspace.cpp

HEADERS += \
    colorselection.h \
    colorselectionform.h \
    drawingcanvas.h \
    editor.h \
    layerbutton.h \
    layersform.h \
    paletteform.h \
    palettepushbutton.h \
    sequence.h \
    timelineform.h \
    toolform.h \
    visibilitybox.h \
    mainworkspace.h

FORMS += \
    colorselectionform.ui \
    editor.ui \
    layersform.ui \
    paletteform.ui \
    timelineform.ui \
    toolform.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
