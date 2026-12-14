#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QGridLayout>
#include <vector>
#include <memory>

#include "ParkingLot.h"
#include "Vehicle.h"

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
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    std::vector<std::unique_ptr<Vehicle>> vehicles;
    ParkingLot parkingLot;

    QGridLayout *parkingLayout;
    int selectedSpotId = -1;

    std::vector<QPushButton*> spotButtons;

    void initializeParkingLot();
    void refreshParkingLot();
    void selectSpot(int spotId);
    void addVehicle();
    void parkVehicle();
    void removeVehicle();
    void toggleCharging();
    void updateChargingButton();
};

#endif