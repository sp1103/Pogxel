#ifndef MAIN_EDITOR_H
#define MAIN_EDITOR_H

#include <QMainWindow>
#include <QKeyEvent>
#include <QGraphicsScene>
#include <QPushButton>
#include <QCheckBox>
#include "model_sequence.h"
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

// ----------------- Charles -- Render ANIM ----------------
private:
    Sequence* sequence;
    void initCharles();

public slots:
    void onRenderSignal(QGraphicsScene* scene);

// ----------------- Isaac -- Pixel Editing ----------------

private:

    void initIsaac(MainWorkspace& model);

public slots:

    void setScene(QGraphicsScene* scene);

signals:

    void created(int, int, int, QColor);
    void setUpLayers();
    void changeColor(QColor);

};
#endif // MAIN_EDITOR_H
