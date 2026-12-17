#ifndef SIMULATIONDATE_H
#define SIMULATIONDATE_H
#include <QList>
#include <QObject>
#include <QDate>

class SimulationDate : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QDate currentDate READ currentDate
                   WRITE setCurrentDate
                       NOTIFY currentDateChanged)
    Q_PROPERTY(bool courseRegistrationOpen READ isCourseRegistrationOpen NOTIFY currentDateChanged)
    Q_PROPERTY(QString registrationPeriodText READ registrationPeriodText NOTIFY currentDateChanged)
    Q_PROPERTY(QString activePeriodStatus READ activePeriodStatus NOTIFY currentDateChanged)

public:
    struct TermDates {
        QDate registrationStart;
        QDate registrationEnd;
        QDate semesterStart;
        QDate midtermStart;
        QDate midtermEnd;
        QDate finalStart;
        QDate semesterEnd;
    };

    explicit SimulationDate(QObject *parent = nullptr);

    QDate currentDate() const;
    QDate earliestDate() const;
    void setCurrentDate(const QDate &date);

    bool isSpringTerm() const;
    bool isFallTerm() const;
    QString activeTermLabel() const;

    bool isCourseRegistrationOpen() const;
    bool isRegistrationApprovalOpen() const;
    bool hasSemesterStarted() const;
    bool isSemesterActive() const;
    bool isMidtermPeriodStarted() const;
    bool isFinalPeriodStarted() const;

    QString registrationPeriodText() const;
    QString approvalPeriodText() const;
    QString semesterStartText() const;
    QString midtermStartText() const;
    QString finalStartText() const;
    QString activePeriodStatus() const;

    Q_INVOKABLE void resetDate();
    Q_INVOKABLE void nextImportantDate();
    Q_INVOKABLE void previousImportantDate();

signals:
    void currentDateChanged();

private:
    const TermDates& activeTermDates() const;

    QDate m_currentDate;
    QList<QDate> importantDates;
    TermDates m_fall;
    TermDates m_spring;
};

#endif
