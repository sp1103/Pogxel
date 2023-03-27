#ifndef EDITOR_H
#define EDITOR_H

#include <QMainWindow>
#include <QKeyEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class Editor; }
QT_END_NAMESPACE

class Editor : public QMainWindow
{
    Q_OBJECT

public:
    Editor(QWidget *parent = nullptr);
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
    QWidget* parentForPaletteButtons;

};
#endif // EDITOR_H
