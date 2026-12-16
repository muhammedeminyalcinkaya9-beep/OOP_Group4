#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "addvehicledialog.h"

#include <QMessageBox>
#include <QSignalBlocker>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , selectedSpotId(-1)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupParkingLot();

    connect(ui->btnAddVehicle, &QPushButton::clicked, this, &MainWindow::onAddVehicleClicked);
    connect(ui->btnPark, &QPushButton::clicked, this, &MainWindow::onParkClicked);
    connect(ui->btnRemove, &QPushButton::clicked, this, &MainWindow::onRemoveClicked);
    connect(ui->btnStartCharge, &QPushButton::clicked, this, &MainWindow::onStartChargeClicked);
    connect(ui->btnStopCharge, &QPushButton::clicked, this, &MainWindow::onStopChargeClicked);

    refreshUI();
}

MainWindow::~MainWindow()
{
    for (Vehicle* v : vehicles) {
        delete v;
    }
    delete ui;
}

// 9 tane slot oluşturma
void MainWindow::setupParkingLot()
{
    // 9 park yeri oluştur (4 Car, 3 Electric, 2 Motorcycle)
    lot.addSpot(SpotType::Car);
    lot.addSpot(SpotType::Electric);
    lot.addSpot(SpotType::Motorcycle);
    lot.addSpot(SpotType::Car);
    lot.addSpot(SpotType::Electric);
    lot.addSpot(SpotType::Car);
    lot.addSpot(SpotType::Motorcycle);
    lot.addSpot(SpotType::Electric);
    lot.addSpot(SpotType::Car);

    const std::vector<ParkingSpot>& spots = lot.getSpots();
    int cols = 3;

    for (size_t i = 0; i < spots.size(); ++i) {
        int id = spots[i].getId();
        QPushButton* btn = new QPushButton(this);
        btn->setMinimumSize(130, 95);
        btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

        connect(btn, &QPushButton::clicked, this, [this, id]() {
            onSpotClicked(id);
        });

        int row = static_cast<int>(i) / cols;
        int col = static_cast<int>(i) % cols;
        ui->gridLayoutSpots->addWidget(btn, row, col);
        spotButtons[id] = btn;
    }
}

void MainWindow::onAddVehicleClicked()
{
    AddVehicleDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString plate = dialog.getPlate();
        QString type = dialog.getVehicleType();

        if (plate.isEmpty()) {
            QMessageBox::warning(this, "Invalid Input", "Plate number cannot be empty.");
            return;
        }

        for (Vehicle* v : vehicles) {
            if (QString::fromStdString(v->getPlate()).compare(plate, Qt::CaseInsensitive) == 0) {
                QMessageBox::warning(this, "Duplicate Plate", "A vehicle with this plate already exists.");
                return;
            }
        }

        Vehicle* newVehicle = nullptr;
        if (type == "Car") {
            newVehicle = new Car(plate.toStdString());
        } else if (type == "Electric Car") {
            newVehicle = new ElectricCar(plate.toStdString());
        } else if (type == "Motorcycle") {
            newVehicle = new Motorcycle(plate.toStdString());
        }

        if (newVehicle != nullptr) {
            vehicles.push_back(newVehicle);
            ui->listVehicles->addItem(plate + " (" + type + ")");
            ui->listVehicles->setCurrentRow(ui->listVehicles->count() - 1);
            ui->statusbar->showMessage("Added vehicle: " + plate + " (" + type + ")", 3000);
        }
    }
}

void MainWindow::onSpotClicked(int spotId)
{
    selectedSpotId = spotId;
    refreshUI();
}

void MainWindow::onParkClicked()
{
    int row = ui->listVehicles->currentRow();
    if (row < 0 || row >= static_cast<int>(vehicles.size())) {
        QMessageBox::warning(this, "Selection Required", "Please select a vehicle from the list first.");
        return;
    }

    if (selectedSpotId == -1) {
        QMessageBox::warning(this, "Selection Required", "Please select a parking spot from the grid.");
        return;
    }

    Vehicle* v = vehicles[row];
    if (isVehicleAlreadyParked(v)) {
        QMessageBox::warning(this, "Already Parked", "This vehicle is already parked in a spot.");
        return;
    }

    if (!lot.parkVehicle(v, selectedSpotId)) {
        QMessageBox::warning(this, "Parking Failed",
                             "Cannot park here. Spot is either occupied or incompatible with this vehicle type.");
        return;
    }

    ui->statusbar->showMessage("Parked " + QString::fromStdString(v->getPlate()) +
                                   " in Spot #" + QString::number(selectedSpotId), 3000);
    refreshUI();
}

void MainWindow::onRemoveClicked()
{
    if (selectedSpotId == -1) {
        QMessageBox::warning(this, "Selection Required", "Please select a parking spot first.");
        return;
    }

    Vehicle* removed = lot.removeVehicle(selectedSpotId);
    if (removed == nullptr) {
        QMessageBox::warning(this, "Empty Spot", "Selected spot is already empty.");
        return;
    }

    ui->statusbar->showMessage("Removed " + QString::fromStdString(removed->getPlate()) +
                                   " from Spot #" + QString::number(selectedSpotId), 3000);
    refreshUI();
}

void MainWindow::onStartChargeClicked()
{
    if (selectedSpotId == -1) {
        QMessageBox::warning(this, "Selection Required", "Please select a parking spot first.");
        return;
    }

    if (!lot.startCharging(selectedSpotId)) {
        QMessageBox::warning(this, "Charging Failed",
                             "Charging requires an ElectricCar parked in an Electric spot.");
        return;
    }

    ui->statusbar->showMessage("Started charging at Spot #" + QString::number(selectedSpotId), 3000);
    refreshUI();
}

void MainWindow::onStopChargeClicked()
{
    if (selectedSpotId == -1) {
        QMessageBox::warning(this, "Selection Required", "Please select a parking spot first.");
        return;
    }

    if (!lot.stopCharging(selectedSpotId)) {
        QMessageBox::warning(this, "Stop Charging Failed",
                             "No actively charging electric vehicle at this spot.");
        return;
    }

    ui->statusbar->showMessage("Stopped charging at Spot #" + QString::number(selectedSpotId), 3000);
    refreshUI();
}

void MainWindow::refreshUI()
{
    const std::vector<ParkingSpot>& spots = lot.getSpots();

    for (const ParkingSpot& spot : spots) {
        int id = spot.getId();
        QPushButton* btn = spotButtons.value(id, nullptr);
        if (!btn) continue;

        QString typeStr = spotTypeToString(spot.getType());
        QString text = "Spot #" + QString::number(id) + " [" + typeStr + "]\n";

        // Spot tipine göre çerçeve rengi
        QString borderColor = "#3b82f6"; // Car: Mavi
        if (spot.getType() == SpotType::Electric) borderColor = "#10b981"; // Electric: Yeşil
        else if (spot.getType() == SpotType::Motorcycle) borderColor = "#f59e0b"; // Motor: Turuncu

        QString bgColor = "#f8fafc"; // Boş: Açık gri-beyaz

        if (spot.isOccupied()) {
            Vehicle* v = spot.getVehicle();
            QString plate = QString::fromStdString(v->getPlate());

            ElectricCar* ec = dynamic_cast<ElectricCar*>(v);
            if (ec && ec->isCharging()) {
                bgColor = "#fef08a"; // Şarj oluyor: Sarı
                text += plate + "\n[CHARGING]";
            } else {
                bgColor = "#dbeafe"; // Dolu: Açık mavi
                text += plate + "\nOCCUPIED";
            }
        } else {
            text += "EMPTY";
        }

        // Seçili spot kalın siyah çerçeve ile vurgulanır
        QString borderWidth = (id == selectedSpotId) ? "4px" : "2px";
        if (id == selectedSpotId) borderColor = "#111827";

        btn->setText(text);
        btn->setStyleSheet(QString(
                               "QPushButton {"
                               "  background-color: %1;"
                               "  border: %2 solid %3;"
                               "  border-radius: 8px;"
                               "  font-weight: bold;"
                               "  color: #1e293b;"
                               "}"
                               ).arg(bgColor, borderWidth, borderColor));
    }

    // Kayıtlı araçlar listesini güncelle
    {
        QSignalBlocker blocker(ui->listVehicles);
        for (size_t i = 0; i < vehicles.size(); ++i) {
            if (static_cast<int>(i) >= ui->listVehicles->count()) break;
            const Vehicle* v = vehicles[i];
            const ParkingSpot* parkedSpot = findVehicleSpot(v);
            QString itemText = QString::fromStdString(v->getPlate()) +
                               " (" + QString::fromStdString(v->getType()) + ")";
            if (parkedSpot != nullptr) {
                const ElectricCar* ec = dynamic_cast<const ElectricCar*>(v);
                if (ec && ec->isCharging()) {
                    itemText += " [Spot #" + QString::number(parkedSpot->getId()) + " - CHARGING]";
                } else {
                    itemText += " [Spot #" + QString::number(parkedSpot->getId()) + "]";
                }
            }
            ui->listVehicles->item(static_cast<int>(i))->setText(itemText);
        }
    }

    // Sağdaki Seçili Spot Detay Etiketini Güncelle
    if (selectedSpotId == -1) {
        ui->lblSpotDetails->setText("Select a spot from the grid.");
    } else {
        const ParkingSpot* s = lot.getSpot(selectedSpotId);
        if (s) {
            QString info = "Spot Number: #" + QString::number(s->getId()) + "\n";
            info += "Spot Type: " + spotTypeToString(s->getType()) + "\n";

            if (s->isOccupied()) {
                Vehicle* v = s->getVehicle();
                info += "Vehicle: " + QString::fromStdString(v->getPlate()) +
                        " (" + QString::fromStdString(v->getType()) + ")\n";

                ElectricCar* ec = dynamic_cast<ElectricCar*>(v);
                if (ec && ec->isCharging()) {
                    info += "Status: Occupied - CHARGING";
                } else {
                    info += "Status: Occupied";
                }
            } else {
                info += "Status: Empty";
            }
            ui->lblSpotDetails->setText(info);
        }
    }
}

QString MainWindow::spotTypeToString(SpotType type) const
{
    switch (type) {
    case SpotType::Car: return "CAR";
    case SpotType::Electric: return "ELECTRIC";
    case SpotType::Motorcycle: return "MOTORCYCLE";
    }
    return "UNKNOWN";
}

const ParkingSpot* MainWindow::findVehicleSpot(const Vehicle* v) const
{
    for (const ParkingSpot& s : lot.getSpots()) {
        if (s.isOccupied() && s.getVehicle() == v) {
            return &s;
        }
    }
    return nullptr;
}

bool MainWindow::isVehicleAlreadyParked(const Vehicle* v) const
{
    return findVehicleSpot(v) != nullptr;
}
