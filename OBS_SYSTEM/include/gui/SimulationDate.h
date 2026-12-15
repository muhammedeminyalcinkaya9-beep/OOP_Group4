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
    explicit SimulationDate(QObject *parent = nullptr);

    QDate currentDate() const;
    void setCurrentDate(const QDate &date);

    bool isCourseRegistrationOpen() const;
    QString registrationPeriodText() const;
    QString activePeriodStatus() const;

    Q_INVOKABLE void resetDate();
    Q_INVOKABLE void nextImportantDate();
    Q_INVOKABLE void previousImportantDate();

signals:
    void currentDateChanged();

private:
    QDate m_currentDate;
    QList<QDate> importantDates;
    QDate m_registrationStart;
    QDate m_registrationEnd;
    QDate m_semesterStart;
    QDate m_midtermStart;
    QDate m_midtermEnd;
    QDate m_finalStart;
    QDate m_semesterEnd;
};

#endif