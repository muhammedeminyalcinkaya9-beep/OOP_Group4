#include "MainWindow.h"
#include "ui_MainWindow.h"

MainWindow::MainWindow(FrameCaller& frameCaller,
                       AuthFrame& authFrame,
                       StudentMainFrame& studentFrame,
                       AcademicianMainFrame& academicianFrame,
                       SimulationDate& simulationDate,
                       QWidget* parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow),
      m_frameCaller(frameCaller) {
    ui->setupUi(this);

    m_homeWidget = new HomeWidget(authFrame, this);
    m_loginWidget = new LoginWidget(authFrame, this);
    m_studentDashboard = new StudentDashboardWidget(studentFrame, simulationDate, this);
    m_academicianDashboard = new AcademicianDashboardWidget(academicianFrame, simulationDate, this);

    ui->pageStack->addWidget(m_homeWidget);
    ui->pageStack->addWidget(m_loginWidget);
    ui->pageStack->addWidget(m_studentDashboard);
    ui->pageStack->addWidget(m_academicianDashboard);

    connect(&m_frameCaller, &FrameCaller::currentPageChanged, this, &MainWindow::syncPage);
    syncPage();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::syncPage() {
    const QString page = m_frameCaller.currentPage();
    if (page == "studentLogin" || page == "academicianLogin" || page == "login") {
        m_loginWidget->resetInputs();
        ui->pageStack->setCurrentWidget(m_loginWidget);
    } else if (page == "studentDashboard") {
        ui->pageStack->setCurrentWidget(m_studentDashboard);
    } else if (page == "academicianDashboard") {
        ui->pageStack->setCurrentWidget(m_academicianDashboard);
    } else {
        ui->pageStack->setCurrentWidget(m_homeWidget);
    }
}
