#ifndef FORM_TIMELINE_H
#define FORM_TIMELINE_H

#include <QWidget>
#include <QRadioButton>
#include <QButtonGroup>
#include "model_sequence.h"

namespace Ui {
class TimelineForm;
}

// note with a class like this that has pointers, even though they are intended to be singletons,
// we should consider applying rule of three.
class TimelineForm : public QWidget
{
    Q_OBJECT

public:
    explicit TimelineForm(QWidget *parent = nullptr);
    ~TimelineForm();

private:
    Ui::TimelineForm *ui;
    Sequence* sequence;
    QButtonGroup* frameSelectors;

    void addFrameSelector();
    void removeFrameSelector();

signals:
    void activeScene(QGraphicsScene* scene);
    void frameRateChanged(const QString& frameString);

public slots:
    // relays to propagate signals from Ui user interactions
    void onActiveScene(QGraphicsScene* scene);
    void onFrameSelected(int buttonID, bool checked);
    void onLoadTestAnimation();
    void onSaveFile();
    void onLoadFile();
};

#endif // FORM_TIMELINE_H
