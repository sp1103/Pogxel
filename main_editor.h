#ifndef MAIN_EDITOR_H
#define MAIN_EDITOR_H

#include <QMainWindow>
#include <QKeyEvent>
#include <QGraphicsScene>
#include <QPushButton>
#include <QCheckBox>
#include "main_workspace.h"
#include "model_colorselection.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Editor; }
QT_END_NAMESPACE

class Editor : public QMainWindow
{
    Q_OBJECT

public:
    Editor(MainWorkspace& canvasModel, QWidget *parent = nullptr);
    ~Editor();

private:
    Ui::Editor *ui;
    ColorSelection colorWheel;

protected:
    void keyPressEvent(QKeyEvent* event);

private:

    void initIsaac(MainWorkspace& model);

public slots:

    void onDisplayScene(QGraphicsScene* scene);

signals:

    void created(int, int, int, QColor);
    void setUpLayers();
    void changeColor(QColor);

};
#endif // MAIN_EDITOR_H
