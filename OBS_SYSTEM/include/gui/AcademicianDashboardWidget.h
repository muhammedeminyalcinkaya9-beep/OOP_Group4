#ifndef ACADEMICIAN_DASHBOARD_WIDGET_H
#define ACADEMICIAN_DASHBOARD_WIDGET_H

#include <QButtonGroup>
#include <QWidget>
#include "AcademicianMainFrame.h"
#include "SimulationDate.h"

namespace Ui {
class AcademicianDashboard;
}

class AcademicianDashboardWidget : public QWidget {
    Q_OBJECT

public:
    explicit AcademicianDashboardWidget(AcademicianMainFrame& academicianFrame,
                                        SimulationDate& simulationDate,
                                        QWidget* parent = nullptr);
    ~AcademicianDashboardWidget() override;

private slots:
    void onSessionOpened();
    void refreshHeaderAndDate();
    void refreshActiveSection();
    void selectSection(const QString& key);

private:
    Ui::AcademicianDashboard* ui;
    AcademicianMainFrame& m_frame;
    SimulationDate& m_simDate;
    QButtonGroup* m_menuGroup;
    QString m_currentKey;

    void populateOverview();
    void populateTableSection(const QString& key);
    void populateApprovalsSection();
    void reloadGradeCoursesAndRoster();
    void populateGradesRoster();
    void reloadAttendanceCoursesAndRoster();
    void populateAttendanceRoster();
    void populateTodoSection();
};

#endif // ACADEMICIAN_DASHBOARD_WIDGET_H
