#ifndef MODEL_COLORSELECTION_H
#define MODEL_COLORSELECTION_H

#include <QObject>
#include <QColor>

class ColorSelection : public QObject
{
    Q_OBJECT
    QColor currentColor;

public:
    explicit ColorSelection(QObject *parent = nullptr);

signals:
    void addColorToPalette(QColor color);

public slots:
    void onColorAdded();
    void setCurrentColor(const QColor& newColor);

};

#endif // MODEL_COLORSELECTION_H
