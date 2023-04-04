// TODO Deprecated

/*!
 * The data model for interchange of color information in the editor
 *
 * \authors Charles Knudson, Joren Larm
 * \date 4/4/2023
*/

#ifndef MODEL_COLORSELECTION_H
#define MODEL_COLORSELECTION_H

#include <QObject>
#include <QColor>

/*!
 * \brief The ColorSelection class Manages the transfer of data from the color menu and all color users
 */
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
