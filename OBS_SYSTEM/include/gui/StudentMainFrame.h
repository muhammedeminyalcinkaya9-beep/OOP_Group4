#ifndef STUDENTMAINFRAME_H
#define STUDENTMAINFRAME_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <memory>
#include "DataStorageManager.h"
#include "SimulationDate.h"
#include "Student.h"

class StudentMainFrame : public QObject {
    Q_OBJECT

public:
    explicit StudentMainFrame(DataStorageManager& storage,
                              SimulationDate& simulationDate,
                              QObject* parent = nullptr);
    ~StudentMainFrame() override = default;

    QString studentDisplayName() const;
    QString studentName() const;
    QString agnoText() const;
    QString totalCreditsText() const;
    QString activeCoursesText() const;
    QString totalAbsencesText() const;
    bool courseRegistrationOpen() const;
    QString registrationStatusText() const;

    void openSession(std::unique_ptr<Student> student);

    QVariantList initDashboardCards();
    QVariantList viewGeneralInfo();
    QVariantList viewAcademicCalendar();
    QVariantList viewAdvisorInfo();
    QVariantList viewCourseSchedule();
    QVariantList viewExamSchedule();
    QVariantList viewGrades();
    QStringList availableGpaTerms();
    QVariantList viewSemesterGPA(const QString& termFilter = QString());
    QVariantList viewTranscript();
    QVariantMap exportTranscriptToDesktop();
    QVariantList viewAttendance(int semesterFilter = 0);
    QVariantList viewTodoList();
    QVariantList availableCourseRows(int semesterFilter = 0);
    QVariantMap registerCourse(const QString& courseCode);
    QVariantMap changePassword(const QString& oldPass, const QString& newPass);
    QVariantMap addTodo(const QString& task);
    QVariantMap removeTodo(int index);

public slots:
    void logout();

signals:
    void sessionOpened();
    void summaryChanged();
    void registrationStateChanged();
    void dataUpdated();
    void logoutRequested();

private slots:
    void onSimulationDateChanged();

private:
    DataStorageManager& m_storage;
    SimulationDate& m_simulationDate;
    std::unique_ptr<Student> m_student;

    QString m_studentDisplayName;
    QString m_agnoText;
    QString m_totalCreditsText;
    QString m_activeCoursesText;
    QString m_totalAbsencesText;
    QStringList m_todoItems;

    QString lookupCourseName(const QString& code) const;
    QString lookupCourseInstructorName(const QString& code) const;
    QString lookupStudentEnrollmentGrade(const QString& code) const;
    bool isCourseInActiveTerm(const QString& code) const;

    void refreshSummaryStats();
    void refreshTodoItems();
};

#endif // STUDENTMAINFRAME_H
