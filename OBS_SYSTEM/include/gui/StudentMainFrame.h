#ifndef STUDENTMAINFRAME_H
#define STUDENTMAINFRAME_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <memory>
#include "DataStorageManager.h"
#include "SimulationDate.h"
#include "Student.h"

class StudentMainFrame : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString activeMenu READ activeMenu NOTIFY activeMenuChanged)
    Q_PROPERTY(QString contentText READ contentText NOTIFY contentTextChanged)
    Q_PROPERTY(QString studentDisplayName READ studentDisplayName NOTIFY summaryChanged)
    Q_PROPERTY(QString agnoText READ agnoText NOTIFY summaryChanged)
    Q_PROPERTY(QString totalCreditsText READ totalCreditsText NOTIFY summaryChanged)
    Q_PROPERTY(QString activeCoursesText READ activeCoursesText NOTIFY summaryChanged)
    Q_PROPERTY(QString totalAbsencesText READ totalAbsencesText NOTIFY summaryChanged)
    Q_PROPERTY(bool courseRegistrationOpen READ courseRegistrationOpen NOTIFY registrationStateChanged)
    Q_PROPERTY(QString registrationStatusText READ registrationStatusText NOTIFY registrationStateChanged)
    Q_PROPERTY(QStringList availableCourses READ availableCourses NOTIFY registrationDataChanged)
    Q_PROPERTY(QStringList selectedCourses READ selectedCourses NOTIFY registrationDataChanged)
    Q_PROPERTY(QStringList pendingCourses READ pendingCourses NOTIFY registrationDataChanged)
    Q_PROPERTY(QStringList activeCourseCodes READ activeCourseCodes NOTIFY gradesFilterChanged)
    Q_PROPERTY(QString selectedGradeCourse READ selectedGradeCourse NOTIFY gradesFilterChanged)
    Q_PROPERTY(QStringList todoItems READ todoItems NOTIFY todoItemsChanged)
    Q_PROPERTY(QString actionFeedback READ actionFeedback NOTIFY actionFeedbackChanged)
    Q_PROPERTY(bool actionFeedbackIsError READ actionFeedbackIsError NOTIFY actionFeedbackChanged)

public:
    explicit StudentMainFrame(DataStorageManager& storage,
                              SimulationDate& simulationDate,
                              QObject* parent = nullptr);
    ~StudentMainFrame() override = default;

    QString activeMenu() const;
    QString contentText() const;
    QString studentDisplayName() const;
    QString agnoText() const;
    QString totalCreditsText() const;
    QString activeCoursesText() const;
    QString totalAbsencesText() const;
    bool courseRegistrationOpen() const;
    QString registrationStatusText() const;
    QStringList availableCourses() const;
    QStringList selectedCourses() const;
    QStringList pendingCourses() const;
    QStringList activeCourseCodes() const;
    QString selectedGradeCourse() const;
    QStringList todoItems() const;
    QString actionFeedback() const;
    bool actionFeedbackIsError() const;

    // AuthFrame giris basarili olunca giris yapan Student nesnesini buraya verir
    void openSession(std::unique_ptr<Student> student);

public slots:
    void onMenuSelected(const QString& menuName);
    void selectGradeCourse(const QString& courseCode);
    void addCourse(const QString& courseItem);
    void removeCourse(const QString& courseCode);
    void submitCourseRegistration();
    void changePassword(const QString& oldPass,
                        const QString& newPass,
                        const QString& confirmPass);
    void addTodoTask(const QString& task);
    void removeTodoTask(int index);
    void onLogoutClicked();

signals:
    void activeMenuChanged();
    void contentTextChanged();
    void summaryChanged();
    void registrationStateChanged();
    void registrationDataChanged();
    void gradesFilterChanged();
    void todoItemsChanged();
    void actionFeedbackChanged();
    void logoutRequested(); // AuthFrame dinler, ana menuye doner

private slots:
    void onSimulationDateChanged();

private:
    DataStorageManager& m_storage;
    SimulationDate& m_simulationDate;
    std::unique_ptr<Student> m_student; // Frame -> Student -> StudentLayer

    QString m_activeMenu;
    QString m_contentText;
    QString m_studentDisplayName;
    QString m_agnoText;
    QString m_totalCreditsText;
    QString m_activeCoursesText;
    QString m_totalAbsencesText;
    QStringList m_availableCourses;
    QStringList m_selectedCourses;
    QStringList m_pendingCourses;
    QStringList m_activeCourseCodes;
    QString m_selectedGradeCourse;
    QStringList m_todoItems;
    QString m_actionFeedback;
    bool m_actionFeedbackIsError;

    void setContentText(const QString& text);
    void setActionFeedback(const QString& message, bool isError);
    void refreshSummaryStats();
    void refreshRegistrationState();
    void refreshCourseRegistrationData();
    void refreshTodoItems();
    void refreshCurrentMenuContent();
};

#endif // STUDENTMAINFRAME_H
