#ifndef FORM_TOOLS_H
#define FORM_TOOLS_H

#include <QWidget>

namespace Ui {
class ToolsForm;
}

class ToolsForm : public QWidget
{
    Q_OBJECT

public:
    explicit ToolsForm(QWidget *parent = nullptr);
    ~ToolsForm();

public slots:

    void onPenToolClicked();
    void onEraserToolClicked();

signals:

    void toolSelected(int);

private:
    Ui::ToolsForm *ui;
};

#endif // FORM_TOOLS_H
