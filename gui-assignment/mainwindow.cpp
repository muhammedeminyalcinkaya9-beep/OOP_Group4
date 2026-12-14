#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "Car.h"
#include "ElectricCar.h"
#include "Motorcycle.h"
#include <QRegularExpression>

#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setStyleSheet(R"(
    QMainWindow, QWidget#centralwidget {
        background-color: #0f172a;
        color: #f1f5f9;
    }

    QLabel {
        color: #e2e8f0;
        font-size: 14px;
    }

    QLabel#titleLabel {
        font-size: 28px;
        font-weight: bold;
        padding: 10px;
    }

    QLabel#totalLabel,
    QLabel#availableLabel,
    QLabel#occupiedLabel {
        background-color: #1e293b;
        border-radius: 10px;
        font-size: 20px;
        font-weight: bold;
        padding: 16px;
    }

    QLabel#availableLabel {
        color: #4ade80;
    }

    QLabel#occupiedLabel {
        color: #f87171;
    }

    QGroupBox {
        background-color: #1e293b;
        border: 1px solid #334155;
        border-radius: 12px;
        margin-top: 18px;
        padding: 12px;
        font-size: 15px;
        font-weight: bold;
        color: #f1f5f9;
    }

    QGroupBox::title {
        subcontrol-origin: margin;
        left: 15px;
        padding: 0 6px;
    }

    QPushButton {
        background-color: #334155;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 12px;
        font-size: 14px;
        font-weight: bold;
    }

    QPushButton:hover {
        background-color: #475569;
    }

    QPushButton:pressed {
        background-color: #1e293b;
    }

    QPushButton:disabled {
        background-color: #273244;
        color: #64748b;
    }

    QPushButton#addVehicleButton {
        background-color: #2563eb;
    }

    QPushButton#addVehicleButton:hover {
        background-color: #3b82f6;
    }

    QComboBox, QLineEdit {
        background-color: #0f172a;
        color: white;
        border: 1px solid #475569;
        border-radius: 8px;
        padding: 10px;
        font-size: 14px;
    }

    QComboBox QAbstractItemView {
        background-color: #1e293b;
        color: white;
        selection-background-color: #2563eb;
    }

    QLabel#detailsLabel {
        background-color: #0f172a;
        border-radius: 8px;
        padding: 15px;
    }

    QLabel#statusLabel {
        background-color: #1e293b;
        color: #4ade80;
        border-radius: 8px;
        padding: 10px;
    }

    QDialog {
        background-color: #0f172a;
    }
)");

    parkingLayout = new QGridLayout(ui->parkingGroupBox);

    initializeParkingLot();
    refreshParkingLot();

    connect(ui->addVehicleButton,
            &QPushButton::clicked,
            this,
            &MainWindow::addVehicle);

    connect(ui->parkButton,
            &QPushButton::clicked,
            this,
            &MainWindow::parkVehicle);

    connect(ui->removeButton,
            &QPushButton::clicked,
            this,
            &MainWindow::removeVehicle);
    connect(ui->chargingButton,
            &QPushButton::clicked,
            this,
            &MainWindow::toggleCharging);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initializeParkingLot()
{
    parkingLot.addSpot(SpotType::Car);
    parkingLot.addSpot(SpotType::Car);
    parkingLot.addSpot(SpotType::Car);
    parkingLot.addSpot(SpotType::Electric);
    parkingLot.addSpot(SpotType::Electric);
    parkingLot.addSpot(SpotType::Motorcycle);
    parkingLot.addSpot(SpotType::Motorcycle);
    parkingLot.addSpot(SpotType::Car);
}

void MainWindow::refreshParkingLot()

{

    for (auto *button : spotButtons)
        delete button;

    spotButtons.clear();

    int index = 0;
    int occupied = 0;

    for (const auto &spot : parkingLot.getSpots())
    {
        QString type;
        QString color;

        switch (spot.getType())
        {
        case SpotType::Car:
            type = "Car";
            color = "#64748b";
            break;

        case SpotType::Electric:
            type = "Electric";
            color = "#2563eb";
            break;

        case SpotType::Motorcycle:
            type = "Motorcycle";
            color = "#d97706";
            break;
        }

        QString status = "Available";

        if (spot.isOccupied())
        {
            occupied++;

            status = "Occupied\n" +
                     QString::fromStdString(
                         spot.getVehicle()->getPlate());

            color = "#b91c1c";
            ElectricCar *car =
                dynamic_cast<ElectricCar*>(spot.getVehicle());

            if (car && car->isCharging())
            {
                status += "\nCharging...";
                color = "#059669";
            }
        }

        QPushButton *button = new QPushButton(
            QString("Spot %1\n%2\n%3")
                .arg(spot.getId())
                .arg(type)
                .arg(status));

        button->setMinimumHeight(100);
        button->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding);

        QString border = (spot.getId() == selectedSpotId)
                             ? "3px solid white"
                             : "3px solid transparent";

        button->setStyleSheet(
            QString(
                "QPushButton {"
                "background-color: %1;"
                "color: white;"
                "border: %2;"
                "border-radius: 12px;"
                "font-size: 15px;"
                "font-weight: bold;"
                "}"
                "QPushButton:hover {"
                "border: 3px solid #94a3b8;"
                "}"
                ).arg(color, border));

        int id = spot.getId();

        connect(button, &QPushButton::clicked,
                this, [this, id]() {
                    selectSpot(id);
                });

        parkingLayout->addWidget(button, index / 4, index % 4);

        spotButtons.push_back(button);
        index++;
    }

    ui->totalLabel->setText(
        QString("Total: %1").arg(index));

    ui->availableLabel->setText(
        QString("Available: %1").arg(index - occupied));

    ui->occupiedLabel->setText(
        QString("Occupied: %1").arg(occupied));
    updateChargingButton();
}


void MainWindow::selectSpot(int spotId)
{
    selectedSpotId = spotId;

    ui->detailsLabel->setText(
        QString("Selected Spot: %1").arg(spotId));

    refreshParkingLot();
}
void MainWindow::addVehicle()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Add Vehicle");
    dialog.setMinimumWidth(350);

    QFormLayout *layout = new QFormLayout(&dialog);

    QLineEdit *plateInput = new QLineEdit(&dialog);
    plateInput->setPlaceholderText("06ABC1234");

    QComboBox *typeInput = new QComboBox(&dialog);
    typeInput->addItem("Car");
    typeInput->addItem("ElectricCar");
    typeInput->addItem("Motorcycle");

    QDialogButtonBox *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok |
            QDialogButtonBox::Cancel,
        &dialog);

    buttons->button(QDialogButtonBox::Ok)
        ->setText("Add Vehicle");

    layout->addRow("License Plate:", plateInput);
    layout->addRow("Vehicle Type:", typeInput);
    layout->addRow(buttons);

    connect(buttons, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);

    connect(buttons, &QDialogButtonBox::accepted,
            &dialog, [&]() {

                QString plate = plateInput->text()
                .trimmed()
                    .toUpper();

                if (plate.isEmpty())
                {
                    QMessageBox::warning(
                        &dialog, "Invalid Input",
                        "License plate cannot be empty.");
                    return;
                }
                plate.remove(' ');

                QRegularExpression plateRegex(
                    R"(^(0[1-9]|[1-7][0-9]|8[01])([A-Z]{1}[0-9]{4,5}|[A-Z]{2}[0-9]{3,4}|[A-Z]{3}[0-9]{2,3})$)"
                    );

                if (!plateRegex.match(plate).hasMatch())
                {
                    QMessageBox::warning(
                        &dialog,
                        "Invalid Plate",
                        "Please enter a valid Turkish license plate.\n"
                        "Example: 06ABC123");

                    return;
                }

                for (const auto &vehicle : vehicles)
                {
                    if (vehicle->getPlate() ==
                        plate.toStdString())
                    {
                        QMessageBox::warning(
                            &dialog, "Duplicate Plate",
                            "This vehicle already exists.");
                        return;
                    }
                }

                QString type = typeInput->currentText();

                if (type == "Car")
                {
                    vehicles.push_back(
                        std::make_unique<Car>(
                            plate.toStdString()));
                }
                else if (type == "ElectricCar")
                {
                    vehicles.push_back(
                        std::make_unique<ElectricCar>(
                            plate.toStdString()));
                }
                else
                {
                    vehicles.push_back(
                        std::make_unique<Motorcycle>(
                            plate.toStdString()));
                }

                ui->vehicleComboBox->addItem(
                    plate + " - " + type, plate);

                ui->vehicleComboBox->setCurrentIndex(
                    ui->vehicleComboBox->count() - 1);

                ui->statusLabel->setText(
                    "Vehicle added: " + plate);

                dialog.accept();
            });


    dialog.exec();
}
void MainWindow::parkVehicle()
{
    if (selectedSpotId == -1)
    {
        QMessageBox::warning(this, "Warning",
                             "Please select a parking spot.");
        return;
    }

    QString plate = ui->vehicleComboBox
                        ->currentData().toString();

    Vehicle *selectedVehicle = nullptr;

    for (const auto &vehicle : vehicles)
    {
        if (vehicle->getPlate() == plate.toStdString())
        {
            selectedVehicle = vehicle.get();
            break;
        }
    }

    if (selectedVehicle == nullptr)
    {
        QMessageBox::warning(this, "Warning",
                             "Please select a vehicle.");
        return;
    }

    for (const auto &spot : parkingLot.getSpots())
    {
        if (spot.getVehicle() == selectedVehicle)
        {
            QMessageBox::warning(this, "Warning",
                                 "Vehicle is already parked.");
            return;
        }
    }

    if (!parkingLot.parkVehicle(selectedVehicle,
                                selectedSpotId))
    {
        QMessageBox::warning(this, "Parking Failed",
                             "Spot is occupied or incompatible.");
        return;
    }

    refreshParkingLot();

    ui->statusLabel->setText(
        "Vehicle parked: " + plate);
}void MainWindow::removeVehicle()
{
    if (selectedSpotId == -1)
    {
        QMessageBox::warning(this, "Warning",
                             "Please select a parking spot.");
        return;
    }

    Vehicle *removedVehicle =
        parkingLot.removeVehicle(selectedSpotId);

    if (removedVehicle == nullptr)
    {
        QMessageBox::warning(this, "Warning",
                             "This parking spot is empty.");
        return;
    }

    refreshParkingLot();

    ui->statusLabel->setText(
        "Vehicle removed: " +
        QString::fromStdString(removedVehicle->getPlate()));
}void MainWindow::toggleCharging()
{
    ParkingSpot *spot = parkingLot.getSpot(selectedSpotId);

    if (!spot || !spot->isOccupied())
        return;

    ElectricCar *car =
        dynamic_cast<ElectricCar*>(spot->getVehicle());

    if (!car)
        return;

    bool success;
    bool wasCharging = car->isCharging();

    if (wasCharging)
        success = parkingLot.stopCharging(selectedSpotId);
    else
        success = parkingLot.startCharging(selectedSpotId);

    if (!success)
    {
        QMessageBox::warning(this, "Charging Failed",
                             "Charging operation is not allowed.");
        return;
    }

    ui->statusLabel->setText(
        wasCharging ? "Charging stopped."
                    : "Charging started.");

    refreshParkingLot();
}void MainWindow::updateChargingButton()
{
    ui->chargingButton->setEnabled(false);
    ui->chargingButton->setText("Start Charging");

    ParkingSpot *spot = parkingLot.getSpot(selectedSpotId);

    if (!spot || !spot->isOccupied())
        return;

    if (spot->getType() != SpotType::Electric)
        return;

    ElectricCar *car =
        dynamic_cast<ElectricCar*>(spot->getVehicle());

    if (!car)
        return;

    ui->chargingButton->setEnabled(true);

    ui->chargingButton->setText(
        car->isCharging() ? "Stop Charging"
                          : "Start Charging");
}