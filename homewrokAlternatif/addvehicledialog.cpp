#include "addvehicledialog.h"
#include "ui_addvehicledialog.h"

#include <QMessageBox>

AddVehicleDialog::AddVehicleDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AddVehicleDialog)
{
    ui->setupUi(this);
    ui->editPlate->setFocus();
}

AddVehicleDialog::~AddVehicleDialog()
{
    delete ui;
}

QString AddVehicleDialog::getPlate() const
{
    return ui->editPlate->text().trimmed();
}

QString AddVehicleDialog::getVehicleType() const
{
    return ui->comboBox->currentText();
}

void AddVehicleDialog::accept()
{
    if (getPlate().isEmpty()) {
        QMessageBox::warning(this, "Invalid Input", "Plate number cannot be empty.");
        ui->editPlate->setFocus();
        return;
    }
    QDialog::accept();
}
