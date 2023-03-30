#ifndef FORM_TIMELINE_H
#define FORM_TIMELINE_H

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

signals:
    void playButtonClicked();
    void stopButtonClicked();

public slots:
    void onPlayButtonClicked();
    void onStopButtonClicked();
};

#endif // FORM_TIMELINE_H
