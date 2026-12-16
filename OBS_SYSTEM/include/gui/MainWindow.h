#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "AcademicianDashboardWidget.h"
#include "AcademicianMainFrame.h"
#include "AuthFrame.h"
#include "FrameCaller.h"
#include "HomeWidget.h"
#include "LoginWidget.h"
#include "SimulationDate.h"
#include "StudentDashboardWidget.h"
#include "StudentMainFrame.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(FrameCaller& frameCaller,
                        AuthFrame& authFrame,
                        StudentMainFrame& studentFrame,
                        AcademicianMainFrame& academicianFrame,
                        SimulationDate& simulationDate,
                        QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void syncPage();

private:
    Ui::MainWindow* ui;
    FrameCaller& m_frameCaller;
    HomeWidget* m_homeWidget;
    LoginWidget* m_loginWidget;
    StudentDashboardWidget* m_studentDashboard;
    AcademicianDashboardWidget* m_academicianDashboard;
};

#endif // MAINWINDOW_H
