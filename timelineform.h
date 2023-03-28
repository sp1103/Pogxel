#ifndef TIMELINEFORM_H
#define TIMELINEFORM_H

#include <QWidget>

namespace Ui {
class TimelineForm;
}

class TimelineForm : public QWidget
{
    Q_OBJECT

public:
    explicit TimelineForm(QWidget *parent = nullptr);
    ~TimelineForm();

private:
    Ui::TimelineForm *ui;
};

#endif // TIMELINEFORM_H
