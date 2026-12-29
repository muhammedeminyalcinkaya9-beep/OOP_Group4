#ifndef ACADEMICIANMAINFRAME_H
#define ACADEMICIANMAINFRAME_H

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include <memory>
#include "Academician.h"
#include "DataStorageManager.h"
#include "SimulationDate.h"

class AcademicianMainFrame : public QObject {
    Q_OBJECT

public:
    explicit AcademicianMainFrame(DataStorageManager& storage,
                                  SimulationDate& simulationDate,
                                  QObject* parent = nullptr);
    ~AcademicianMainFrame() override = default;

    QString academicianName() const;

    void openSession(std::unique_ptr<Academician> academician);

    QVariantList initDashboardCards();
    QVariantList viewGeneralInfo();
    QVariantList viewAcademicCalendar();
    QVariantList viewAdvisees();
    QVariantList viewGivenCourses();
    QVariantList viewCourseSchedule();
    QVariantList viewExamSchedule();
    QVariantList viewTodoList();
    QVariantList viewPendingRegistrations();
    QVariantMap approveCourseRegistration(const QString& studentNo,
                                          const QString& courseCode,
                                          bool approve);
    QVariantList viewCourseRoster(const QString& courseCode);
    QVariantMap enterGrades(const QString& studentNo,
                            const QString& courseCode,
                            const QVariantMap& scores);
    QVariantMap assignLetterGrade(const QString& studentNo,
                                  const QString& courseCode,
                                  const QString& letterGrade);
    QList<int> gradeBoundaries(const QString& courseCode) const;
    QVariantMap setGradeBoundaries(const QString& courseCode, const QList<int>& limits);
    QVariantMap finalizeCourseGrades(const QString& courseCode);
    QVariantMap recordAttendance(const QString& studentNo,
                                 const QString& courseCode,
                                 int hours);
    QVariantMap changePassword(const QString& oldPass, const QString& newPass);
    QVariantMap addTodo(const QString& task);
    QVariantMap removeTodo(int index);

public slots:
    void logout();

signals:
    void sessionOpened();
    void summaryChanged();
    void dataUpdated();
    void logoutRequested();

private:
    DataStorageManager& m_storage;
    SimulationDate& m_simulationDate;
    std::unique_ptr<Academician> m_academician;

    QString lookupCourseName(const QString& code) const;
    QString lookupCourseCredit(const QString& code) const;
    bool isCourseInActiveTerm(const QString& code) const;
    QString lookupStudentDepartment(const QString& studentNo) const;
    QString lookupEnrollmentLetter(const QString& studentNo, const QString& courseCode) const;
    QString evaluateCoursePrerequisites(const QString& studentNo,
                                        const QString& courseCode,
                                        bool& allMet) const;
};

#endif // ACADEMICIANMAINFRAME_H
