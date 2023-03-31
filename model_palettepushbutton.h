#ifndef MODEL_PALETTEPUSHBUTTON_H
#define MODEL_PALETTEPUSHBUTTON_H

#include <QPushButton>
#include <QObject>

class PalettePushButton : public QPushButton
{
    Q_OBJECT

    QColor paletteColor;

public:
    PalettePushButton(QWidget* parent, QColor color);

private slots:
    void prepareToSendcolor();

signals:
    void sendColor(QColor color);

};

#endif // MODEL_PALETTEPUSHBUTTON_H
