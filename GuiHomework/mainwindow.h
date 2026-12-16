#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QMap>
#include <vector>

#include "ParkingLot.h"
#include "Vehicle.h"
#include "Car.h"
#include "ElectricCar.h"
#include "Motorcycle.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onAddVehicleClicked();
    void onSpotClicked(int spotId);
    void onParkClicked();
    void onRemoveClicked();
    void onStartChargeClicked();
    void onStopChargeClicked();

private:
    ParkingLot lot;
    std::vector<Vehicle*> vehicles;
    QMap<int, QPushButton*> spotButtons;
    int selectedSpotId;

    void setupParkingLot();
    void refreshUI();
    QString spotTypeToString(SpotType type) const;
    const ParkingSpot* findVehicleSpot(const Vehicle* v) const;
    bool isVehicleAlreadyParked(const Vehicle* v) const;

    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
