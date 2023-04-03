QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    creationdialog.cpp \
    form_colormenu.cpp \
    form_colorselection.cpp \
    form_layers.cpp \
    form_palette.cpp \
    form_timeline.cpp \
    form_tools.cpp \
    main.cpp \
    main_drawingcanvas.cpp \
    main_editor.cpp \
    main_layerbutton.cpp \
    main_visibilitybox.cpp \
    main_workspace.cpp \
    model_colorselection.cpp \
    model_palettepushbutton.cpp \
    model_sequence.cpp

HEADERS += \
    ToolsEnum.h \
    creationdialog.h \
    form_colormenu.h \
    form_colorselection.h \
    form_layers.h \
    form_palette.h \
    form_timeline.h \
    form_tools.h \
    main_drawingcanvas.h \
    main_editor.h \
    main_layerbutton.h \
    main_visibilitybox.h \
    main_workspace.h \
    model_colorselection.h \
    model_palettepushbutton.h \
    model_sequence.h

FORMS += \
    creationdialog.ui \
    form_colormenu.ui \
    form_colorselection.ui \
    form_layers.ui \
    form_palette.ui \
    form_timeline.ui \
    form_tools.ui \
    main_editor.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
