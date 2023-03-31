#include "main_editor.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWorkspace canvas;
    Editor w(canvas);
    w.show();
    return a.exec();
}
