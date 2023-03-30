QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    drawingcanvas.cpp \
    form_colorselection.cpp \
    form_layers.cpp \
    form_palette.cpp \
    form_timeline.cpp \
    form_tools.cpp \
    layerbutton.cpp \
    main.cpp \
    editor.cpp \
    model_colorselection.cpp \
    model_sequence.cpp \
    palettepushbutton.cpp \
    visibilitybox.cpp \
    mainworkspace.cpp

HEADERS += \
    drawingcanvas.h \
    editor.h \
    form_colorselection.h \
    form_layers.h \
    form_palette.h \
    form_timeline.h \
    form_tools.h \
    layerbutton.h \
    model_colorselection.h \
    model_sequence.h \
    palettepushbutton.h \
    visibilitybox.h \
    mainworkspace.h

FORMS += \
    editor.ui \
    form_colorselection.ui \
    form_layers.ui \
    form_palette.ui \
    form_timeline.ui \
    form_tools.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
