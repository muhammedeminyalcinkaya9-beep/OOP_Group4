#ifndef STUDENTDASHBOARDWIDGET_H
#define STUDENTDASHBOARDWIDGET_H

#include <QButtonGroup>
#include <QWidget>
#include "SimulationDate.h"
#include "StudentMainFrame.h"

namespace Ui {
class StudentDashboard;
}

class StudentDashboardWidget : public QWidget {
    Q_OBJECT

public:
    explicit StudentDashboardWidget(StudentMainFrame& studentFrame,
                                    SimulationDate& simulationDate,
                                    QWidget* parent = nullptr);
    ~StudentDashboardWidget() override;

private slots:
    void onSessionOpened();
    void refreshHeaderAndDate();
    void refreshActiveSection();
    void selectSection(const QString& key);

private:
    Ui::StudentDashboard* ui;
    StudentMainFrame& m_frame;
    SimulationDate& m_simDate;
    QButtonGroup* m_menuGroup;
    QString m_currentKey;

    void populateOverview();
    void populateTableSection(const QString& key);
    void populateRegistrationSection();
    void populateTodoSection();
};

#endif // STUDENTDASHBOARDWIDGET_H
