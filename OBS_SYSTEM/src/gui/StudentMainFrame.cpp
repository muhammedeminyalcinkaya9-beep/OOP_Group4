#include "StudentMainFrame.h"
#include "CourseGradingConfig.h"
#include "UiHelpers.h"
#include <QDir>
#include <QFile>
#include <QMap>
#include <QSet>
#include <QStandardPaths>
#include <QTextStream>

namespace {
QString extractPrefixedValue(const QString& text, const QString& prefix, const QString& fallback) {
    const QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        if (line.startsWith(prefix))
            return line.mid(prefix.size()).trimmed();
    }
    return fallback;
}

double letterToPoints(const QString& letter) {
    if (letter == "AA") return 4.0;
    if (letter == "BA") return 3.5;
    if (letter == "BB") return 3.0;
    if (letter == "CB") return 2.5;
    if (letter == "CC") return 2.0;
    if (letter == "DC") return 1.5;
    if (letter == "DD") return 1.0;
    if (letter == "FD") return 0.5;
    if (letter == "FF") return 0.0;
    return -1.0;
}

QString examTypeLabel(const QString& rawType) {
    const QString t = rawType.trimmed().toLower();
    if (t == "midterm") return QStringLiteral("Midterm");
    if (t == "final") return QStringLiteral("Final");
    if (t == "lab") return QStringLiteral("Lab");
    if (t == "project") return QStringLiteral("Project");
    return rawType.trimmed();
}
} // namespace

StudentMainFrame::StudentMainFrame(DataStorageManager& storage,
                                   SimulationDate& simulationDate,
                                   QObject* parent)
    : QObject(parent),
      m_storage(storage),
      m_simulationDate(simulationDate),
      m_agnoText("0.00"),
      m_totalCreditsText("0"),
      m_activeCoursesText("0"),
      m_totalAbsencesText("0") {
    connect(&m_simulationDate,
            &SimulationDate::currentDateChanged,
            this,
            &StudentMainFrame::onSimulationDateChanged);
}

QString StudentMainFrame::studentDisplayName() const { return m_studentDisplayName; }

QString StudentMainFrame::studentName() const {
    if (!m_student)
        return m_studentDisplayName;
    const QString id = QString::fromStdString(m_student->getID());
    if (m_studentDisplayName.isEmpty() || m_studentDisplayName == id)
        return id;
    return m_studentDisplayName + " (" + id + ")";
}

QString StudentMainFrame::agnoText() const { return m_agnoText; }
QString StudentMainFrame::totalCreditsText() const { return m_totalCreditsText; }
QString StudentMainFrame::activeCoursesText() const { return m_activeCoursesText; }
QString StudentMainFrame::totalAbsencesText() const { return m_totalAbsencesText; }

bool StudentMainFrame::courseRegistrationOpen() const {
    return m_simulationDate.isCourseRegistrationOpen();
}

QString StudentMainFrame::registrationStatusText() const {
    const QString period = m_simulationDate.registrationPeriodText();
    if (m_simulationDate.isCourseRegistrationOpen())
        return QStringLiteral("Course registration is OPEN (") + period + QStringLiteral(") — You can submit registration requests for eligible courses.");
    return QStringLiteral("Course registration is CLOSED (Active window: ") + period +
           QStringLiteral(") — Change Simulation Date at the bottom-left to open it.");
}

QString StudentMainFrame::lookupCourseName(const QString& code) const {
    for (const std::string& line : m_storage.getCourseList()) {
        if (line.empty() || line[0] == '#')
            continue;
        const QStringList parts = QString::fromStdString(line).split('|');
        if (parts.size() >= 2 && parts[0].trimmed() == code)
            return parts[1].trimmed();
    }
    return code;
}

QString StudentMainFrame::lookupCourseInstructorName(const QString& code) const {
    QString acadId;
    for (const std::string& line : m_storage.getCourseList()) {
        if (line.empty() || line[0] == '#')
            continue;
        const QStringList parts = QString::fromStdString(line).split('|');
        if (parts.size() >= 5 && parts[0].trimmed() == code) {
            acadId = parts[4].trimmed();
            break;
        }
    }
    if (acadId.isEmpty())
        return QStringLiteral("-");

    for (const std::string& uline : m_storage.getUsersList()) {
        if (uline.empty() || uline[0] == '#')
            continue;
        const QStringList uparts = QString::fromStdString(uline).split('|');
        if (uparts.size() >= 4 && uparts[0].trimmed() == "ACADEMICIAN" && uparts[1].trimmed() == acadId)
            return uparts[3].trimmed();
    }
    return acadId;
}

QString StudentMainFrame::lookupStudentEnrollmentGrade(const QString& code) const {
    if (!m_student)
        return QString();
    const QString stuId = QString::fromStdString(m_student->getID());
    QString latestGrade;
    for (const std::string& line : m_storage.getEnrollmentsList()) {
        const QString qline = QString::fromStdString(line).trimmed();
        if (qline.isEmpty() || qline.startsWith('#'))
            continue;
        const QStringList parts = qline.split("->");
        if (parts.isEmpty() || parts[0].trimmed() != stuId)
            continue;
        for (int i = 1; i < parts.size(); ++i) {
            const int colon = parts[i].lastIndexOf(':');
            if (colon > 0 && parts[i].left(colon).trimmed() == code)
                latestGrade = parts[i].mid(colon + 1).trimmed();
        }
    }
    return latestGrade;
}

bool StudentMainFrame::isCourseInActiveTerm(const QString& code) const {
    const QString target = code.trimmed();
    for (const std::string& line : m_storage.getCourseList()) {
        if (line.empty() || line[0] == '#')
            continue;
        const QStringList parts = QString::fromStdString(line).split('|');
        if (parts.size() >= 7 && parts[0].trimmed() == target) {
            const int sem = parts[6].trimmed().toInt();
            if (sem > 0)
                return (sem % 2 == 0) == m_simulationDate.isSpringTerm();
            return true;
        }
    }
    return true;
}

void StudentMainFrame::openSession(std::unique_ptr<Student> student) {
    m_student = std::move(student);
    m_todoItems.clear();
    refreshSummaryStats();
    refreshTodoItems();
    emit sessionOpened();
}

void StudentMainFrame::refreshSummaryStats() {
    if (!m_student) {
        m_studentDisplayName.clear();
        m_agnoText = "0.00";
        m_totalCreditsText = "0";
        m_activeCoursesText = "0";
        m_totalAbsencesText = "0";
        emit summaryChanged();
        return;
    }

    const QDate simDate = m_simulationDate.currentDate();
    const int academicYear = (simDate.month() >= 9) ? simDate.year() : (simDate.year() - 1);
    const QString generalInfo = QString::fromStdString(
        m_student->viewGeneralInfo(m_storage, academicYear));
    const QString fallbackId = QString::fromStdString(m_student->getID());
    m_studentDisplayName = extractPrefixedValue(generalInfo, "Full Name:", fallbackId);
    m_activeCoursesText = extractPrefixedValue(generalInfo, "Active Courses:", "0");

    const double agno = m_student->calculateAgno(m_storage);
    m_agnoText = QString::number(agno, 'f', 2);

    const QString transcript = QString::fromStdString(m_student->viewTranscript(m_storage));
    m_totalCreditsText = extractPrefixedValue(transcript, "Total Credits:", "0");

    int totalAbsences = 0;
    if (m_simulationDate.hasSemesterStarted()) {
        const QString attendance = QString::fromStdString(m_student->viewAttendance(m_storage));
        for (const QString& line : attendance.split('\n', Qt::SkipEmptyParts)) {
            const int idx = line.indexOf("Absence:");
            if (idx >= 0) {
                bool ok = false;
                const int count = line.mid(idx + QStringLiteral("Absence:").size()).trimmed().toInt(&ok);
                if (ok && count > 0)
                    totalAbsences += count;
            }
        }
    }
    m_totalAbsencesText = QString::number(totalAbsences);
    emit summaryChanged();
}

void StudentMainFrame::refreshTodoItems() {
    m_todoItems.clear();
    if (m_student) {
        const QString raw = QString::fromStdString(m_student->viewTodoList());
        if (raw != "No pending tasks.") {
            for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
                const int dotIndex = line.indexOf(". ");
                m_todoItems.append(dotIndex >= 0 ? line.mid(dotIndex + 2) : line);
            }
        }
    }
}

QVariantList StudentMainFrame::initDashboardCards() {
    refreshSummaryStats();
    return QVariantList{
        QVariantMap{{"title", QStringLiteral("Cumulative GPA (CGPA)")}, {"value", m_agnoText}},
        QVariantMap{{"title", QStringLiteral("Completed Credits")}, {"value", m_totalCreditsText}},
        QVariantMap{{"title", QStringLiteral("Active Courses")}, {"value", m_activeCoursesText}},
        QVariantMap{{"title", QStringLiteral("Total Absences (Hours)")}, {"value", m_totalAbsencesText}}
    };
}

QVariantList StudentMainFrame::viewGeneralInfo() {
    QVariantList rows;
    if (!m_student)
        return rows;

    rows.append(QVariantMap{
        {"label", QStringLiteral("Student ID")},
        {"value", QString::fromStdString(m_student->getID())}
    });
    rows.append(QVariantMap{
        {"label", QStringLiteral("Role")},
        {"value", UiHelpers::displayRoleName(*m_student)}
    });

    const QDate simDate = m_simulationDate.currentDate();
    const int academicYear = (simDate.month() >= 9) ? simDate.year() : (simDate.year() - 1);
    const QString raw = QString::fromStdString(
        m_student->viewGeneralInfo(m_storage, academicYear));
    if (!raw.contains("not found", Qt::CaseInsensitive)) {
        for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
            const int colon = line.indexOf(':');
            if (colon > 0) {
                const QString key = line.left(colon).trimmed();
                rows.append(QVariantMap{
                    {"label", key},
                    {"value", line.mid(colon + 1).trimmed()}
                });
            }
        }
    }

    rows.append(QVariantMap{
        {"label", QStringLiteral("Simulation Date / Term")},
        {"value", m_simulationDate.currentDate().toString("dd.MM.yyyy") + " (" + m_simulationDate.activePeriodStatus() + ")"}
    });
    return rows;
}

QVariantList StudentMainFrame::viewAcademicCalendar() {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString raw = QString::fromStdString(m_student->viewAcademicCalendar(m_storage));
    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const int sep = line.indexOf(" - ");
        if (sep > 0) {
            rows.append(QVariantMap{
                {"date", line.left(sep).trimmed()},
                {"title", line.mid(sep + 3).trimmed()}
            });
        }
    }
    return rows;
}

QVariantList StudentMainFrame::viewAdvisorInfo() {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString raw = QString::fromStdString(m_student->viewAdvisorInfo(m_storage));
    if (raw.contains("not found", Qt::CaseInsensitive))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const int colon = line.indexOf(':');
        if (colon > 0) {
            const QString key = line.left(colon).trimmed();
            rows.append(QVariantMap{
                {"label", key},
                {"value", line.mid(colon + 1).trimmed()}
            });
        }
    }
    return rows;
}

QVariantList StudentMainFrame::viewCourseSchedule() {
    QVariantList rows;
    if (!m_student || !m_simulationDate.hasSemesterStarted())
        return rows;

    const QString raw = QString::fromStdString(m_student->viewCourseSchedule(m_storage));
    if (raw.contains("not found", Qt::CaseInsensitive) || raw.contains("No weekly schedule", Qt::CaseInsensitive))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const QStringList parts = line.split('|');
        if (parts.size() >= 4) {
            const QString code = parts[0].trimmed();
            if (!isCourseInActiveTerm(code))
                continue;
            rows.append(QVariantMap{
                {"code", code},
                {"name", lookupCourseName(code)},
                {"day", parts[1].trimmed()},
                {"time", parts[2].trimmed()},
                {"room", parts[3].trimmed()}
            });
        }
    }
    return rows;
}

QVariantList StudentMainFrame::viewExamSchedule() {
    QVariantList rows;
    if (!m_student || !m_simulationDate.hasSemesterStarted())
        return rows;

    const QString raw = QString::fromStdString(m_student->viewExamSchedule(m_storage));
    if (raw.contains("not found", Qt::CaseInsensitive) || raw.contains("No exam schedule", Qt::CaseInsensitive))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const QStringList parts = line.split('|');
        if (parts.size() >= 3) {
            const QString left = parts[0].trimmed();
            const int dash = left.indexOf(" - ");
            const QString code = dash > 0 ? left.left(dash).trimmed() : left;
            if (!isCourseInActiveTerm(code))
                continue;
            const QString typeStr = dash > 0 ? examTypeLabel(left.mid(dash + 3)) : QString();
            const QString displayName = typeStr.isEmpty()
                                            ? lookupCourseName(code)
                                            : lookupCourseName(code) + " (" + typeStr + ")";
            rows.append(QVariantMap{
                {"code", code},
                {"name", displayName},
                {"examDate", parts[1].trimmed()},
                {"room", parts[2].trimmed()}
            });
        }
    }
    return rows;
}

QVariantList StudentMainFrame::viewGrades() {
    QVariantList rows;
    // Do not display grades during pre-registration or course registration
    if (!m_student || !m_simulationDate.hasSemesterStarted())
        return rows;

    const bool midVisible = m_simulationDate.isMidtermPeriodStarted();
    const bool finalVisible = m_simulationDate.isFinalPeriodStarted();
    const std::vector<std::string> activeCodes = m_student->getActiveCourseCodes(m_storage);
    QMap<QString, QMap<QString, QString>> gradeMap;

    const QString rawGrades = QString::fromStdString(m_student->viewGrades(m_storage));
    if (!rawGrades.contains("not found", Qt::CaseInsensitive) && !rawGrades.contains("No grades", Qt::CaseInsensitive)) {
        for (const QString& line : rawGrades.split('\n', Qt::SkipEmptyParts)) {
            const int dash = line.indexOf(" - ");
            const int colon = line.indexOf(':');
            if (colon > 0 && dash > colon) {
                const QString code = line.left(colon).trimmed();
                const QString examType = line.mid(colon + 1, dash - colon - 1).trimmed().toLower();
                const QString rawScore = line.mid(dash + 3).trimmed();
                bool okScore = false;
                const double scoreVal = rawScore.toDouble(&okScore);
                gradeMap[code][examType] = okScore ? QString::number(scoreVal, 'g', 4) : rawScore;
            }
        }
    }

    auto formatScore = [&](const QString& code, const QString& key, bool visible) -> QString {
        if (!CourseGradingConfig::hasComponent(code, key))
            return QString();
        if (!visible)
            return QStringLiteral("-");
        return gradeMap[code].value(key, QStringLiteral("-"));
    };

    for (const std::string& stdCode : activeCodes) {
        const QString code = QString::fromStdString(stdCode);
        const bool isPastFallCourse = m_simulationDate.isSpringTerm() && !isCourseInActiveTerm(code);
        const bool courseMidVisible = isPastFallCourse || midVisible;
        const bool courseFinalVisible = isPastFallCourse || finalVisible;

        const QString mid = formatScore(code, QStringLiteral("midterm"), courseMidVisible);
        const QString quiz = formatScore(code, QStringLiteral("quiz"), true);
        const QString lab = formatScore(code, QStringLiteral("lab"), true);
        const QString homework = formatScore(code, QStringLiteral("homework"), true);
        const QString project = formatScore(code, QStringLiteral("project"), true);
        const QString fin = formatScore(code, QStringLiteral("final"), courseFinalVisible);

        QMap<QString, QString> effectiveScores = gradeMap[code];
        if (!courseMidVisible)
            effectiveScores.remove(QStringLiteral("midterm"));
        if (!courseFinalVisible)
            effectiveScores.remove(QStringLiteral("final"));

        bool allPresent = false;
        const double avgVal = CourseGradingConfig::calculateWeightedAverage(
            code, effectiveScores, courseFinalVisible, allPresent);
        const QString avg = allPresent ? QString::number(avgVal, 'f', 1) : QStringLiteral("-");

        const QString enrollLetter = lookupStudentEnrollmentGrade(code);
        rows.append(QVariantMap{
            {"code", code},
            {"name", lookupCourseName(code)},
            {"midterm", mid},
            {"quiz", quiz},
            {"lab", lab},
            {"homework", homework},
            {"project", project},
            {"finalExam", fin},
            {"average", avg},
            {"letter", enrollLetter.isEmpty() ? QStringLiteral("IP") : enrollLetter}
        });
    }
    return rows;
}

QStringList StudentMainFrame::availableGpaTerms() {
    QStringList terms;
    if (!m_student)
        return terms;

    const QString raw = QString::fromStdString(m_student->viewSemesterGpas(m_storage));
    if (!raw.contains("cannot be calculated", Qt::CaseInsensitive) && !raw.contains("not found", Qt::CaseInsensitive)) {
        for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
            const int colon = line.indexOf(':');
            if (colon > 0) {
                const QString label = line.left(colon).trimmed();
                if (!label.isEmpty())
                    terms.append(label);
            }
        }
    }
    return terms;
}

QVariantList StudentMainFrame::viewSemesterGPA(const QString& termFilter) {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString filter = termFilter.trimmed();
    const bool showAll = filter.isEmpty() || filter == QStringLiteral("All");

    const QString raw = QString::fromStdString(m_student->viewSemesterGpas(m_storage));
    if (!raw.contains("cannot be calculated", Qt::CaseInsensitive) && !raw.contains("not found", Qt::CaseInsensitive)) {
        for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
            const int colon = line.indexOf(':');
            if (colon > 0) {
                const QString label = line.left(colon).trimmed();
                if (!showAll && label != filter)
                    continue;
                bool ok = false;
                const double val = line.mid(colon + 1).trimmed().toDouble(&ok);
                rows.append(QVariantMap{
                    {"label", label + QStringLiteral(" (GPA)")},
                    {"value", ok ? QString::number(val, 'f', 2) : line.mid(colon + 1).trimmed()}
                });
            }
        }
    }

    if (!showAll) {
        const QString stuId = QString::fromStdString(m_student->getID());
        bool okEntry = false;
        const int entryYear = 2000 + stuId.left(2).toInt(&okEntry);
        if (okEntry) {
            QMap<QString, int> courseSem;
            QMap<QString, QString> courseCredit;
            for (const std::string& rawCourse : m_storage.getCourseList()) {
                if (rawCourse.empty() || rawCourse[0] == '#')
                    continue;
                const QStringList parts = QString::fromStdString(rawCourse).split('|');
                if (parts.size() >= 7) {
                    const int sem = parts[6].trimmed().toInt();
                    if (sem >= 1 && sem <= 8) {
                        courseSem[parts[0].trimmed()] = sem;
                        courseCredit[parts[0].trimmed()] = parts[2].trimmed();
                    }
                }
            }

            const QString rawTr = QString::fromStdString(m_student->viewTranscript(m_storage));
            if (!rawTr.contains("not found", Qt::CaseInsensitive) && !rawTr.contains("No completed", Qt::CaseInsensitive)) {
                for (const QString& line : rawTr.split('\n', Qt::SkipEmptyParts)) {
                    if (line.startsWith("Total Credits:") || line.startsWith("CGPA:"))
                        continue;
                    const QStringList parts = line.split('|');
                    if (parts.size() < 2)
                        continue;
                    const QString code = parts[0].trimmed();
                    const QString letter = parts[1].trimmed();
                    const int sem = courseSem.value(code, 0);
                    if (sem <= 0)
                        continue;
                    const int acYear = entryYear + (sem - 1) / 2;
                    const QString semLabel = QString::number(acYear) + "-" +
                                             QString::number(acYear + 1) +
                                             ((sem % 2 == 1) ? QStringLiteral(" Fall")
                                                             : QStringLiteral(" Spring"));
                    if (semLabel == filter) {
                        rows.append(QVariantMap{
                            {"label", code + " - " + lookupCourseName(code) + " (" + courseCredit.value(code) + " Cr)"},
                            {"value", letter}
                        });
                    }
                }
            }
        }
    }

    refreshSummaryStats();
    rows.append(QVariantMap{
        {"label", QStringLiteral("Completed Credits")},
        {"value", m_totalCreditsText}
    });
    rows.append(QVariantMap{
        {"label", QStringLiteral("Cumulative GPA (CGPA)")},
        {"value", m_agnoText}
    });
    return rows;
}

QVariantList StudentMainFrame::viewTranscript() {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString raw = QString::fromStdString(m_student->viewTranscript(m_storage));
    if (raw.contains("not found", Qt::CaseInsensitive) || raw.contains("No completed", Qt::CaseInsensitive))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        if (line.startsWith("Total Credits:") || line.startsWith("CGPA:"))
            continue;
        const QStringList parts = line.split('|');
        if (parts.size() >= 3) {
            const QString code = parts[0].trimmed();
            const QString letter = parts[1].trimmed();
            QString creditStr = parts[2].trimmed();
            creditStr.remove("credits");
            creditStr.remove("credit");
            const double pts = letterToPoints(letter);
            rows.append(QVariantMap{
                {"term", QStringLiteral("Completed")},
                {"code", code},
                {"name", lookupCourseName(code)},
                {"credit", creditStr.trimmed()},
                {"letter", letter},
                {"points", pts >= 0.0 ? QString::number(pts, 'f', 2) : QStringLiteral("-")}
            });
        }
    }
    return rows;
}

QVariantMap StudentMainFrame::exportTranscriptToDesktop() {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};

    const QString desktopDir = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
    if (desktopDir.isEmpty())
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Desktop location not found.")}};

    const QString stuId = QString::fromStdString(m_student->getID());
    const QString fullName = QString::fromStdString(m_student->getFullname());
    const QString dept = QString::fromStdString(m_student->getDepartment());
    const QString filePath = QDir(desktopDir).filePath(QStringLiteral("Transcript_%1.txt").arg(stuId));

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Could not create file: ") + file.errorString()}
        };
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    out << "================================================================================\n";
    out << "                     STUDENT TRANSCRIPT DOCUMENT\n";
    out << "================================================================================\n";
    out << "Student ID : " << stuId << "\n";
    if (!fullName.isEmpty())
        out << "Full Name  : " << fullName << "\n";
    if (!dept.isEmpty())
        out << "Department : " << dept << "\n";
    out << "Date       : " << m_simulationDate.currentDate().toString("dd.MM.yyyy") << "\n";
    out << "--------------------------------------------------------------------------------\n";
    out << QString("%1 | %2 | %3 | %4 | %5\n")
               .arg(QStringLiteral("Code"), -10)
               .arg(QStringLiteral("Course Name"), -38)
               .arg(QStringLiteral("Credits"), -5)
               .arg(QStringLiteral("Grade"), -4)
               .arg(QStringLiteral("Points"));
    out << "--------------------------------------------------------------------------------\n";

    const QVariantList trRows = viewTranscript();
    if (trRows.isEmpty()) {
        out << "No completed course records found.\n";
    } else {
        for (const QVariant& item : trRows) {
            const QVariantMap m = item.toMap();
            out << QString("%1 | %2 | %3 | %4 | %5\n")
                       .arg(m.value("code").toString(), -10)
                       .arg(m.value("name").toString().left(38), -38)
                       .arg(m.value("credit").toString(), -5)
                       .arg(m.value("letter").toString(), -4)
                       .arg(m.value("points").toString());
        }
    }

    out << "--------------------------------------------------------------------------------\n";
    const QVariantList gpaRows = viewSemesterGPA();
    for (const QVariant& item : gpaRows) {
        const QVariantMap m = item.toMap();
        out << m.value("label").toString() << " : " << m.value("value").toString() << "\n";
    }
    out << "================================================================================\n";
    file.close();

    return QVariantMap{
        {"ok", true},
        {"message", QStringLiteral("Transcript saved to Desktop: ") + filePath}
    };
}

QVariantList StudentMainFrame::viewAttendance(int semesterFilter) {
    QVariantList rows;
    if (!m_student || !m_simulationDate.hasSemesterStarted())
        return rows;

    QMap<QString, int> courseSemesterMap;
    if (semesterFilter > 0) {
        for (const std::string& rawCourse : m_storage.getCourseList()) {
            if (rawCourse.empty() || rawCourse[0] == '#')
                continue;
            const QStringList cparts = QString::fromStdString(rawCourse).split('|');
            if (cparts.size() >= 7) {
                const int sem = cparts[6].trimmed().toInt();
                if (sem >= 1 && sem <= 8)
                    courseSemesterMap[cparts[0].trimmed()] =sem;
            }
        }
    }

    const QString raw = QString::fromStdString(m_student->viewAttendance(m_storage));
    if (raw.contains("not found", Qt::CaseInsensitive) || raw.contains("No attendance", Qt::CaseInsensitive))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const QStringList parts = line.split('|');
        if (parts.size() >= 2) {
            const QString code = parts[0].trimmed();
            if (semesterFilter == 0) {
                if (lookupStudentEnrollmentGrade(code) != "IP"
                    || !isCourseInActiveTerm(code))
                    continue;
            } else if (semesterFilter > 0) {
                if (courseSemesterMap.value(code, 0) != semesterFilter)
                    continue;
            }
            QString countStr = parts[1].trimmed();
            const int colon = countStr.indexOf(':');
            if (colon >= 0)
                countStr = countStr.mid(colon + 1).trimmed();
            const int absent = countStr.toInt();
            const int totalHours = 42;
            const double pct = (static_cast<double>(absent) * 100.0) / totalHours;
            rows.append(QVariantMap{
                {"code", code},
                {"name", lookupCourseName(code)},
                {"absentHours", QString::number(absent)},
                {"totalHours", QString::number(totalHours)},
                {"percent", "%" + QString::number(pct, 'f', 1)}
            });
        }
    }
    return rows;
}

QVariantList StudentMainFrame::viewTodoList() {
    QVariantList rows;
    refreshTodoItems();
    for (int i = 0; i < m_todoItems.size(); ++i) {
        rows.append(QVariantMap{
            {"index", i},
            {"text", m_todoItems[i]},
            {"status", QStringLiteral("Active")}
        });
    }
    return rows;
}


QVariantList StudentMainFrame::availableCourseRows(int semesterFilter) {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString stuDept = QString::fromStdString(m_student->getDepartment()).trimmed();

    QMap<QString, QString> acadDeptMap;
    for (const std::string& uline : m_storage.getUsersList()) {
        if (uline.empty() || uline[0] == '#')
            continue;
        const QStringList uparts = QString::fromStdString(uline).split('|');
        if (uparts.size() >= 5 && uparts[0].trimmed() == "ACADEMICIAN")
            acadDeptMap[uparts[1].trimmed()] = uparts[4].trimmed();
    }

    QMap<QString, int> enrolledCounts;
    for (const std::string& eline : m_storage.getEnrollmentsList()) {
        const QString qeline = QString::fromStdString(eline).trimmed();
        if (qeline.isEmpty() || qeline.startsWith('#'))
            continue;
        const QStringList eparts = qeline.split("->");
        for (int i = 1; i < eparts.size(); ++i) {
            const int colon = eparts[i].lastIndexOf(':');
            if (colon > 0) {
                const QString cCode = eparts[i].left(colon).trimmed();
                const QString cStat = eparts[i].mid(colon + 1).trimmed();
                if (cStat == "IP" || cStat == "PENDING")
                    enrolledCounts[cCode] += 1;
            }
        }
    }

    QSet<QString> availableCodes;
    const QString rawAvail = QString::fromStdString(m_student->viewAvailableCourses(m_storage));
    if (rawAvail != "No eligible courses found.") {
        for (const QString& line : rawAvail.split('\n', Qt::SkipEmptyParts)) {
            const int dash = line.indexOf(" - ");
            if (dash > 0)
                availableCodes.insert(line.left(dash).trimmed());
        }
    }

    QSet<QString> pendingCodes;
    const QString rawPending = QString::fromStdString(m_student->viewPendingCourses(m_storage));
    if (rawPending != "No pending courses found.") {
        for (const QString& line : rawPending.split('\n', Qt::SkipEmptyParts))
            pendingCodes.insert(line.trimmed());
    }

    const bool regOpen = m_simulationDate.isCourseRegistrationOpen();
    int deptCourseIndex = 0;

    for (const std::string& rawCourse : m_storage.getCourseList()) {
        if (rawCourse.empty() || rawCourse[0] == '#')
            continue;
        const QString qline = QString::fromStdString(rawCourse).trimmed();
        const QStringList parts = qline.split('|');
        if (parts.size() < 5 || parts[0].trimmed() == "courseCode")
            continue;

        const QString acadId = parts[4].trimmed();
        const QString courseDept = (parts.size() >= 8 && !parts[7].trimmed().isEmpty())
                                       ? parts[7].trimmed()
                                       : acadDeptMap.value(acadId);

        if (!stuDept.isEmpty() && courseDept != stuDept)
            continue;

        const int courseSemester = (parts.size() >= 7 && parts[6].trimmed().toInt() > 0)
                                       ? parts[6].trimmed().toInt()
                                       : qBound(1, (deptCourseIndex / 4) + 1, 8);
        ++deptCourseIndex;

        const bool courseIsSpring = (courseSemester % 2 == 0);
        const bool termMatches = (courseIsSpring == m_simulationDate.isSpringTerm());
        if (!termMatches)
            continue;

        const int courseYear = (courseSemester + 1) / 2;
        if (semesterFilter > 0 && courseYear != semesterFilter)
            continue;

        const QString code = parts[0].trimmed();
        const QString name = parts[1].trimmed();
        const QString credit = parts[2].trimmed();
        const int quota = parts[3].trimmed().toInt();
        const int enrolled = enrolledCounts.value(code, 0);
        const QString quotaText = QString::number(enrolled) + "/" + QString::number(quota);
        const bool quotaFull = (quota > 0 && enrolled >= quota);
        const bool quotaLastSpot = (quota > 0 && !quotaFull && enrolled == quota - 1);

        const QString instructor = lookupCourseInstructorName(code);
        const QString enrollStatus = lookupStudentEnrollmentGrade(code);

        bool prereqMet = true;
        if (parts.size() >= 6 && parts[5].trimmed() != "NONE") {
            for (const QString& req : parts[5].split(',', Qt::SkipEmptyParts)) {
                const double points = letterToPoints(lookupStudentEnrollmentGrade(req.trimmed()));
                if (points < 1.0) // DD (1.0) and above counts as passing
                    prereqMet = false;
            }
        }

        QString statusText;
        bool canReg = false;
        if (pendingCodes.contains(code) || enrollStatus == "PENDING") {
            statusText = QStringLiteral("Pending Approval");
        } else if (enrollStatus == "IP") {
            statusText = QStringLiteral("Enrolled");
        } else if (enrollStatus == "AA") {
            statusText = QStringLiteral("Passed (AA)");
        } else if (enrollStatus == "FF" || enrollStatus == "FD") {
            statusText = quotaFull
                             ? (QStringLiteral("Retake (") + enrollStatus + QStringLiteral(") - Full"))
                             : (QStringLiteral("Retake (") + enrollStatus + QStringLiteral(")"));
            canReg = regOpen && !quotaFull && availableCodes.contains(code);
        } else if (!enrollStatus.isEmpty()) {
            statusText = quotaFull
                             ? (QStringLiteral("Grade Improvement (") + enrollStatus + QStringLiteral(") - Full"))
                             : (QStringLiteral("Grade Improvement (") + enrollStatus + QStringLiteral(")"));
            canReg = regOpen && !quotaFull && availableCodes.contains(code);
        } else if (!prereqMet && !availableCodes.contains(code)) {
            statusText = QStringLiteral("Prerequisite Missing");
        } else if (quotaFull) {
            statusText = QStringLiteral("Quota Full");
        } else if (availableCodes.contains(code)) {
            statusText = regOpen ? QStringLiteral("Available") : QStringLiteral("Registration Closed");
            canReg = regOpen;
        } else {
            statusText = QStringLiteral("Registration Closed");
        }

        rows.append(QVariantMap{
            {"code", code},
            {"name", name},
            {"credit", credit},
            {"quota", quotaText},
            {"quotaFull", quotaFull},
            {"quotaLastSpot", quotaLastSpot},
            {"instructor", instructor},
            {"status", statusText},
            {"canRegister", canReg}
        });
    }
    return rows;
}

QVariantMap StudentMainFrame::registerCourse(const QString& courseCode) {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};

    if (!m_simulationDate.isCourseRegistrationOpen()) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Course registration is closed! Active window: ") +
                            m_simulationDate.registrationPeriodText() +
                            QStringLiteral(". Change Simulation Date at the bottom-left to open it.")}
        };
    }

    const QString trimmed = courseCode.trimmed();
    m_student->viewAvailableCourses(m_storage);
    if (!m_student->addCourseToSelection(trimmed.toStdString())) {
        return QVariantMap{
            {"ok", false},
            {"message", trimmed + QStringLiteral(" could not be selected (quota full or already enrolled).")}
        };
    }

    if (!m_student->submitCourseRegistration(m_storage)) {
        return QVariantMap{
            {"ok", false},
            {"message", trimmed + QStringLiteral(" registration request could not be submitted.")}
        };
    }

    refreshSummaryStats();
    emit dataUpdated();
    return QVariantMap{
        {"ok", true},
        {"message", trimmed + QStringLiteral(" has been submitted for advisor approval (PENDING).")}
    };
}



QVariantMap StudentMainFrame::changePassword(const QString& oldPass, const QString& newPass) {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};

    if (oldPass == newPass) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("New password cannot be the same as the current password.")}
        };
    }

    if (newPass.isEmpty() || newPass != newPass.trimmed() ||
        newPass.contains('|') || newPass.contains('\n') || newPass.contains('\r')) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Password cannot contain '|', line breaks, or leading/trailing spaces.")}
        };
    }

    if (m_student->changePassword(oldPass.toStdString(), newPass.toStdString(), m_storage)) {
        m_student->setPassword(newPass.toStdString());
        return QVariantMap{
            {"ok", true},
            {"message", QStringLiteral("Your password has been updated and saved.")}
        };
    }
    return QVariantMap{
        {"ok", false},
        {"message", QStringLiteral("Current password is incorrect or could not be saved.")}
    };
}

QVariantMap StudentMainFrame::addTodo(const QString& task) {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};
    const QString trimmed = task.trimmed();
    if (trimmed.isEmpty())
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Please enter a non-empty task.")}};
    m_student->addTodoTask(trimmed.toStdString());
    refreshTodoItems();
    return QVariantMap{{"ok", true}, {"message", QStringLiteral("Task added.")}};
}

QVariantMap StudentMainFrame::removeTodo(int index) {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};
    if (m_student->removeTodoTask(index)) {
        refreshTodoItems();
        return QVariantMap{{"ok", true}, {"message", QStringLiteral("Task deleted.")}};
    }
    return QVariantMap{{"ok", false}, {"message", QStringLiteral("Could not delete task.")}};
}

void StudentMainFrame::onSimulationDateChanged() {
    emit registrationStateChanged();
    if (m_student) {
        refreshSummaryStats();
        emit dataUpdated();
    }
}

void StudentMainFrame::logout() {
    m_student.reset();
    m_todoItems.clear();
    refreshSummaryStats();
    emit logoutRequested();
}
