#ifndef TOOLFORM_H
#define TOOLFORM_H

#include <QWidget>

namespace Ui {
class ToolForm;
}

class ToolForm : public QWidget
{
    Q_OBJECT

public:
    explicit ToolForm(QWidget *parent = nullptr);
    ~ToolForm();

public slots:

    void onPenToolClicked();
    void onEraserToolClicked();

signals:

    void toolSelected(int);

private:
    Ui::ToolForm *ui;
};

#endif // TOOLFORM_H
