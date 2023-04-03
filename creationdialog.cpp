#include "creationdialog.h"
#include "ui_creationdialog.h"

CreationDialog::CreationDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CreationDialog)
{
    ui->setupUi(this);

    //Populate frame rate box
    ui->pixel_combo_box->addItem("8");
    ui->pixel_combo_box->addItem("16");
    ui->pixel_combo_box->addItem("32");
    ui->pixel_combo_box->addItem("64");
    ui->pixel_combo_box->addItem("128");
    ui->pixel_combo_box->addItem("256");
    ui->pixel_combo_box->setCurrentIndex(2);

    pixelCount = 32;

    //connect the comboBox with comboBoxChangedd
    connect(ui->pixel_combo_box, &QComboBox::currentIndexChanged, this, &CreationDialog::onComboBoxChanged);
    connect(ui->dialog_controls, &QDialogButtonBox::accepted, this, &CreationDialog::onAccept);
}

CreationDialog::~CreationDialog()
{
    delete ui;
}

void CreationDialog::onComboBoxChanged(int index)
{
    pixelCount = 8 * pow(2, index);
}

void CreationDialog::onAccept()
{
    emit createCanvas(pixelCount);
}
