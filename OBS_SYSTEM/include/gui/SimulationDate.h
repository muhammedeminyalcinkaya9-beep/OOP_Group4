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

public:
    explicit SimulationDate(QObject *parent = nullptr);

    QDate currentDate() const;
    void setCurrentDate(const QDate &date);

    Q_INVOKABLE void resetDate();
    Q_INVOKABLE void nextImportantDate();
    Q_INVOKABLE void previousImportantDate();

signals:
    void currentDateChanged();

private:
    QDate m_currentDate;
    QList<QDate> importantDates;
};

#endif