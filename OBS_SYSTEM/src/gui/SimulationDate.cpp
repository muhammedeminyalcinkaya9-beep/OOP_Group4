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
                line.section('|', 0, 0).trimmed(),
                Qt::ISODate
                );
            const QString eventName = line.section('|', 1, 1).trimmed();

            if (date.isValid()) {
                importantDates.append(date);
                if (eventName == "Ders Kayitlari Baslangici")
                    m_registrationStart = date;
                else if (eventName == "Ders Kayitlari Bitisi")
                    m_registrationEnd = date;
                else if (eventName == "Guz Donemi Ders Baslangici")
                    m_semesterStart = date;
                else if (eventName == "Vize Sinavlari Baslangici")
                    m_midtermStart = date;
                else if (eventName == "Vize Sinavlari Bitisi")
                    m_midtermEnd = date;
                else if (eventName == "Final Sinavlari Baslangici")
                    m_finalStart = date;
                else if (eventName == "Guz Donemi Bitisi")
                    m_semesterEnd = date;
            }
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

bool SimulationDate::isCourseRegistrationOpen() const
{
    return m_registrationStart.isValid() && m_registrationEnd.isValid() &&
           m_currentDate >= m_registrationStart && m_currentDate <= m_registrationEnd;
}

QString SimulationDate::registrationPeriodText() const
{
    if (!m_registrationStart.isValid() || !m_registrationEnd.isValid())
        return QStringLiteral("Belirlenmedi");
    return m_registrationStart.toString("dd.MM.yyyy") + " - " +
           m_registrationEnd.toString("dd.MM.yyyy");
}

QString SimulationDate::activePeriodStatus() const
{
    if (isCourseRegistrationOpen())
        return QStringLiteral("Ders Kayıt Dönemi Aktif");
    if (m_midtermStart.isValid() && m_midtermEnd.isValid() &&
        m_currentDate >= m_midtermStart && m_currentDate <= m_midtermEnd)
        return QStringLiteral("Vize Sınavları Dönemi");
    if (m_finalStart.isValid() && m_semesterEnd.isValid() &&
        m_currentDate >= m_finalStart && m_currentDate <= m_semesterEnd)
        return QStringLiteral("Final Sınavları Dönemi");
    if (m_semesterStart.isValid() && m_semesterEnd.isValid() &&
        m_currentDate >= m_semesterStart && m_currentDate <= m_semesterEnd)
        return QStringLiteral("Güz Dönemi Devam Ediyor");
    return QStringLiteral("Dönem Dışı");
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