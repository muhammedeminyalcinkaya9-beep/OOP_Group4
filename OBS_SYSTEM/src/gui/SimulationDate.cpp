#include "SimulationDate.h"
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <algorithm>

SimulationDate::SimulationDate(QObject *parent)
    : QObject(parent),
    m_currentDate(QDate::currentDate())
{
    QString calendarPath = QCoreApplication::applicationDirPath() + "/data/academic_calendar.txt";
    if (!QFile::exists(calendarPath) && QFile::exists("data/academic_calendar.txt"))
        calendarPath = "data/academic_calendar.txt";

    QFile file(calendarPath);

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
            const QString termField = line.section('|', 2, 2).trimmed();
            const bool isSpring = termField.contains("Bahar", Qt::CaseInsensitive) ||
                                  termField.contains("Spring", Qt::CaseInsensitive);

            if (date.isValid()) {
                importantDates.append(date);
                TermDates& target = isSpring ? m_spring : m_fall;

                if (eventName == "Ders Kayitlari Baslangici")
                    target.registrationStart = date;
                else if (eventName == "Ders Kayitlari Bitisi")
                    target.registrationEnd = date;
                else if (eventName.contains("Donemi Ders Baslangici"))
                    target.semesterStart = date;
                else if (eventName == "Vize Sinavlari Baslangici")
                    target.midtermStart = date;
                else if (eventName == "Vize Sinavlari Bitisi")
                    target.midtermEnd = date;
                else if (eventName == "Final Sinavlari Baslangici")
                    target.finalStart = date;
                else if (eventName.contains("Donemi Bitisi"))
                    target.semesterEnd = date;
            }
        }
    }

    std::sort(importantDates.begin(), importantDates.end());

    // Baslangicta takvimdeki en erken tarihten (orn. Guz Ders Kayitlari Baslangici) baslat
    if (!importantDates.isEmpty())
        m_currentDate = importantDates.first();
}

const SimulationDate::TermDates& SimulationDate::activeTermDates() const
{
    if (isSpringTerm())
        return m_spring;
    return m_fall;
}

QDate SimulationDate::currentDate() const
{
    return m_currentDate;
}

QDate SimulationDate::earliestDate() const
{
    return importantDates.isEmpty() ? QDate::currentDate() : importantDates.first();
}

void SimulationDate::setCurrentDate(const QDate &date)
{
    if (!date.isValid() || m_currentDate == date)
        return;

    m_currentDate = date;
    emit currentDateChanged();
}

bool SimulationDate::isSpringTerm() const
{
    if (!m_spring.registrationStart.isValid())
        return false;
    if (m_fall.semesterEnd.isValid())
        return m_currentDate > m_fall.semesterEnd;
    return m_currentDate >= m_spring.registrationStart;
}

bool SimulationDate::isFallTerm() const
{
    return !isSpringTerm();
}

QString SimulationDate::activeTermLabel() const
{
    return isSpringTerm() ? QStringLiteral("2026-2027 Spring")
                          : QStringLiteral("2026-2027 Fall");
}

bool SimulationDate::isCourseRegistrationOpen() const
{
    const TermDates& t = activeTermDates();
    return t.registrationStart.isValid() && t.registrationEnd.isValid() &&
           m_currentDate >= t.registrationStart && m_currentDate <= t.registrationEnd;
}

bool SimulationDate::isRegistrationApprovalOpen() const
{
    const TermDates& t = activeTermDates();
    if (!t.registrationStart.isValid())
        return false;
    if (t.semesterStart.isValid())
        return m_currentDate >= t.registrationStart && m_currentDate < t.semesterStart;
    return t.registrationEnd.isValid() &&
           m_currentDate >= t.registrationStart && m_currentDate <= t.registrationEnd;
}

bool SimulationDate::hasSemesterStarted() const
{
    const TermDates& t = activeTermDates();
    return t.semesterStart.isValid() && m_currentDate >= t.semesterStart;
}

bool SimulationDate::isSemesterActive() const
{
    const TermDates& t = activeTermDates();
    return t.semesterStart.isValid() && t.semesterEnd.isValid() &&
           m_currentDate >= t.semesterStart && m_currentDate <= t.semesterEnd;
}

bool SimulationDate::isMidtermPeriodStarted() const
{
    const TermDates& t = activeTermDates();
    return t.midtermStart.isValid() && m_currentDate >= t.midtermStart;
}

bool SimulationDate::isFinalPeriodStarted() const
{
    const TermDates& t = activeTermDates();
    return t.finalStart.isValid() && m_currentDate >= t.finalStart;
}

QString SimulationDate::registrationPeriodText() const
{
    const TermDates& t = activeTermDates();
    if (!t.registrationStart.isValid() || !t.registrationEnd.isValid())
        return QStringLiteral("Not set");
    return t.registrationStart.toString("dd.MM.yyyy") + " - " +
           t.registrationEnd.toString("dd.MM.yyyy");
}

QString SimulationDate::approvalPeriodText() const
{
    const TermDates& t = activeTermDates();
    if (!t.registrationStart.isValid())
        return QStringLiteral("Not set");
    const QDate endDate = t.semesterStart.isValid() ? t.semesterStart.addDays(-1) : t.registrationEnd;
    if (!endDate.isValid())
        return QStringLiteral("Not set");
    return t.registrationStart.toString("dd.MM.yyyy") + " - " + endDate.toString("dd.MM.yyyy");
}

QString SimulationDate::semesterStartText() const
{
    const TermDates& t = activeTermDates();
    return t.semesterStart.isValid() ? t.semesterStart.toString("dd.MM.yyyy")
                                     : QStringLiteral("Not set");
}

QString SimulationDate::midtermStartText() const
{
    const TermDates& t = activeTermDates();
    return t.midtermStart.isValid() ? t.midtermStart.toString("dd.MM.yyyy")
                                    : QStringLiteral("Not set");
}

QString SimulationDate::finalStartText() const
{
    const TermDates& t = activeTermDates();
    return t.finalStart.isValid() ? t.finalStart.toString("dd.MM.yyyy")
                                  : QStringLiteral("Not set");
}

QString SimulationDate::activePeriodStatus() const
{
    const TermDates& t = activeTermDates();
    const QString prefix = isSpringTerm() ? QStringLiteral("Spring") : QStringLiteral("Fall");

    if (t.registrationStart.isValid() && m_currentDate < t.registrationStart)
        return prefix + QStringLiteral(" Pre-Registration");
    if (isCourseRegistrationOpen())
        return prefix + QStringLiteral(" - Registration Open");
    if (isRegistrationApprovalOpen())
        return prefix + QStringLiteral(" - Advisor Approval");
    if (t.midtermStart.isValid() && t.midtermEnd.isValid() &&
        m_currentDate >= t.midtermStart && m_currentDate <= t.midtermEnd)
        return prefix + QStringLiteral(" - Midterm Period");
    if (t.finalStart.isValid() && t.semesterEnd.isValid() &&
        m_currentDate >= t.finalStart && m_currentDate <= t.semesterEnd)
        return prefix + QStringLiteral(" - Final Period");
    if (t.semesterStart.isValid() && t.semesterEnd.isValid() &&
        m_currentDate >= t.semesterStart && m_currentDate <= t.semesterEnd)
        return prefix + QStringLiteral(" Term In Progress");
    if (t.semesterEnd.isValid() && m_currentDate > t.semesterEnd)
        return prefix + QStringLiteral(" Term Ended");
    return QStringLiteral("Off-Term");
}

void SimulationDate::resetDate()
{
    setCurrentDate(earliestDate());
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
