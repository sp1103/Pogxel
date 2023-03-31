#ifndef FORM_TIMELINE_H
#define FORM_TIMELINE_H

#include <QWidget>
#include "model_sequence.h"

namespace Ui {
class TimelineForm;
}

class TimelineForm : public QWidget
{
    Q_OBJECT
    Sequence* sequence;

public:
    explicit TimelineForm(QWidget *parent = nullptr);
    ~TimelineForm();

private:
    Ui::TimelineForm *ui;

signals:
    void activeScene(QGraphicsScene* scene);
    void sendCustomFrameRate(int frameRate);

public slots:
    void onActiveScene(QGraphicsScene* scene);
    void activateCustomFrameRate();
};

#endif // FORM_TIMELINE_H
