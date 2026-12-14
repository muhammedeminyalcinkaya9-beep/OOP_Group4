#include "SimulationDate.h"
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <algorithm>

SimulationDate::SimulationDate(QObject *parent)
    : QObject(parent),
    m_currentDate(QDate::currentDate())
{
    QFile file(
        QCoreApplication::applicationDirPath()
        + "/data/academic_calendar.txt"
        );

    if (file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream stream(&file);

        while (!stream.atEnd())
        {
            QString line = stream.readLine().trimmed();

            if (line.isEmpty() || line.startsWith("#"))
                continue;

            QDate date = QDate::fromString(
                line.section('|', 0, 0),
                Qt::ISODate
                );

            if (date.isValid())
                importantDates.append(date);
        }
    }

    std::sort(importantDates.begin(),
              importantDates.end());
}


QDate SimulationDate::currentDate() const
{
    return m_currentDate;
}

void SimulationDate::setCurrentDate(const QDate &date)
{
    if (!date.isValid() || m_currentDate == date)
        return;

    m_currentDate = date;
    emit currentDateChanged();
}

void SimulationDate::resetDate()
{
    setCurrentDate(QDate::currentDate());
}
void SimulationDate::nextImportantDate()
{
    for (const QDate &date : importantDates)
    {
        if (date > m_currentDate)
        {
            setCurrentDate(date);
            return;
        }
    }
}

void SimulationDate::previousImportantDate()
{
    for (int i = importantDates.size() - 1; i >= 0; --i)
    {
        if (importantDates[i] < m_currentDate)
        {
            setCurrentDate(importantDates[i]);
            return;
        }
    }
}