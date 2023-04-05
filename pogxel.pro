QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    colormenuform.cpp \
    creationdialog.cpp \
    drawingcanvas.cpp \
    editor.cpp \
    layerbutton.cpp \
    layersform.cpp \
    main.cpp \
    mainworkspace.cpp \
    palettepushbutton.cpp \
    sequence.cpp \
    timelineform.cpp \
    toolsform.cpp \
    visibilitybox.cpp

HEADERS += \
    colormenuform.h \
    creationdialog.h \
    drawingcanvas.h \
    editor.h \
    layerbutton.h \
    layersform.h \
    mainworkspace.h \
    palettepushbutton.h \
    sequence.h \
    timelineform.h \
    toolsenum.h \
    toolsform.h \
    visibilitybox.h

FORMS += \
    colormenuform.ui \
    creationdialog.ui \
    editor.ui \
    layersform.ui \
    timelineform.ui \
    toolsform.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc \
    breeze.qrc
