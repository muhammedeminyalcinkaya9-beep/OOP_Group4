#ifndef ADDVEHICLEDIALOG_H
#define ADDVEHICLEDIALOG_H

#include <QDialog>
#include <QString>

namespace Ui {
class AddVehicleDialog;
}

class AddVehicleDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddVehicleDialog(QWidget *parent = nullptr);
    ~AddVehicleDialog() override;

    QString getPlate() const;
    QString getVehicleType() const;

    void accept() override;

private:
    Ui::AddVehicleDialog *ui;
};

#endif // ADDVEHICLEDIALOG_H
