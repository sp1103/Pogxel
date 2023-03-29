#ifndef EDITOR_H
#define EDITOR_H

#include <QMainWindow>
#include <QKeyEvent>
#include <QGraphicsScene>
#include <QPushButton>
#include <QCheckBox>
#include "sequence.h"
#include "mainworkspace.h"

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

protected:
    void keyPressEvent(QKeyEvent* event);

// ---------------- JOREN - PALLETTE -------------

    size_t currentPaletteColumn;
    size_t currentPaletteRow;

private slots:
    void onPaletteButtonClick(QColor color);
    void addPalette();

private:
    void initJoren(QWidget* parent);
    void addPaletteButton(QColor color);
    // this saved pointer for parent needs to go away -- a delete would lead to a double free (the pointer is nullptr anyway)
    // TODO: discuss
    QWidget* parentForPaletteButtons;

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
#endif // EDITOR_H
