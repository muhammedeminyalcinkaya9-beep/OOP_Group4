#include "AcademicianMainFrame.h"
#include "CourseGradingConfig.h"
#include "UiHelpers.h"
#include <QMap>
#include <QPair>
#include <QSet>
#include <QStringList>
#include <cmath>

namespace {
    // Order: AA, BA, BB, CB, CC, DC, DD, FD (below FD is FF)
    QString calcPreviewLetter(double avg, const QList<int>& limits) {
        static const QStringList letters = {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD"};
        const double rounded = qRound(avg * 10.0) / 10.0; // displayed rounded average
        for (int i = 0; i < letters.size(); ++i) {
            if (rounded >= limits[i])
                return letters[i];
        }
        return QStringLiteral("FF");
    }

    // Clears previous term exam scores and attendance records when a retake or grade improvement is approved
    void clearStudentCourseGradesAndAttendance(DataStorageManager& storage,
                                               const std::string& studentId,
                                               const std::string& courseCode) {
        // 1) Remove previous exam scores (from [COURSE:examType] sections)
        std::vector<std::string>& grades = storage.getGradesList();
        std::vector<std::string> cleanedGrades;
        cleanedGrades.reserve(grades.size());
        const std::string gradeSectionPrefix = "[" + courseCode + ":";
        bool inCourseGradeSection = false;
        bool gradesChanged = false;

        for (const std::string& line : grades) {
            if (!line.empty() && line.front() == '[' && line.back() == ']') {
                inCourseGradeSection = (line.rfind(gradeSectionPrefix, 0) == 0);
                cleanedGrades.push_back(line);
                continue;
            }
            if (inCourseGradeSection) {
                const std::size_t sep = line.find('|');
                if (sep != std::string::npos && line.substr(0, sep) == studentId) {
                    gradesChanged = true;
                    continue;
                }
            }
            cleanedGrades.push_back(line);
        }
        if (gradesChanged) {
            const std::vector<std::string> originalGrades = grades;
            grades = cleanedGrades;
            if (!storage.updateFile("data/grades.txt"))
                grades = originalGrades;
        }

        // 2) Remove previous attendance record (from [COURSE] section)
        std::vector<std::string>& attendance = storage.getAttendanceList();
        std::vector<std::string> cleanedAttendance;
        cleanedAttendance.reserve(attendance.size());
        const std::string attSection = "[" + courseCode + "]";
        bool inCourseAttSection = false;
        bool attChanged = false;

        for (const std::string& line : attendance) {
            if (!line.empty() && line.front() == '[' && line.back() == ']') {
                inCourseAttSection = (line == attSection);
                cleanedAttendance.push_back(line);
                continue;
            }
            if (inCourseAttSection) {
                const std::size_t sep = line.find('|');
                if (sep != std::string::npos && line.substr(0, sep) == studentId) {
                    attChanged = true;
                    continue;
                }
            }
            cleanedAttendance.push_back(line);
        }
        if (attChanged) {
            const std::vector<std::string> originalAtt = attendance;
            attendance = cleanedAttendance;
            if (!storage.updateFile("data/attendance.txt"))
                attendance = originalAtt;
        }
    }
}

QString acadExamTypeLabel(const QString& rawType) {
    const QString t = rawType.trimmed().toLower();
    if (t == "midterm") return QStringLiteral("Midterm");
    if (t == "final") return QStringLiteral("Final");
    if (t == "lab") return QStringLiteral("Lab");
    if (t == "project") return QStringLiteral("Project");
    return rawType.trimmed();
}


AcademicianMainFrame::AcademicianMainFrame(DataStorageManager& storage,
                                           SimulationDate& simulationDate,
                                           QObject* parent)
    : QObject(parent),
      m_storage(storage),
      m_simulationDate(simulationDate) {
    connect(&m_simulationDate, &SimulationDate::currentDateChanged, this, [this]() {
        emit summaryChanged();
        if (m_academician)
            emit dataUpdated();
    });
}

QString AcademicianMainFrame::academicianName() const {
    if (!m_academician)
        return QString();
    const QString fullName = QString::fromStdString(m_academician->getFullname());
    const QString id = QString::fromStdString(m_academician->getID());
    return fullName.isEmpty() ? id : fullName + " (" + id + ")";
}

QString AcademicianMainFrame::lookupCourseName(const QString& code) const {
    for (const std::string& line : m_storage.getCourseList()) {
        if (line.empty() || line[0] == '#')
            continue;
        const QStringList parts = QString::fromStdString(line).split('|');
        if (parts.size() >= 2 && parts[0].trimmed() == code)
            return parts[1].trimmed();
    }
    return code;
}

QString AcademicianMainFrame::lookupCourseCredit(const QString& code) const {
    for (const std::string& line : m_storage.getCourseList()) {
        if (line.empty() || line[0] == '#')
            continue;
        const QStringList parts = QString::fromStdString(line).split('|');
        if (parts.size() >= 3 && parts[0].trimmed() == code)
            return parts[2].trimmed();
    }
    return QStringLiteral("0");
}

bool AcademicianMainFrame::isCourseInActiveTerm(const QString& code) const {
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

QString AcademicianMainFrame::lookupStudentDepartment(const QString& studentNo) const {
    for (const std::string& line : m_storage.getUsersList()) {
        if (line.empty() || line[0] == '#')
            continue;
        const QStringList parts = QString::fromStdString(line).split('|');
        if (parts.size() >= 5 && parts[0].trimmed() == "STUDENT" && parts[1].trimmed() == studentNo)
            return parts[4].trimmed();
    }
    return QStringLiteral("-");
}

QString AcademicianMainFrame::lookupEnrollmentLetter(const QString& studentNo,
                                                     const QString& courseCode) const {
    QString latest;
    for (const std::string& line : m_storage.getEnrollmentsList()) {
        const QString qline = QString::fromStdString(line).trimmed();
        if (qline.isEmpty() || qline.startsWith('#'))
            continue;
        const QStringList parts = qline.split("->");
        if (parts.isEmpty() || parts[0].trimmed() != studentNo)
            continue;
        for (int i = 1; i < parts.size(); ++i) {
            const int colon = parts[i].lastIndexOf(':');
            if (colon > 0 && parts[i].left(colon).trimmed() == courseCode)
                latest = parts[i].mid(colon + 1).trimmed();
        }
    }
    return latest.isEmpty() ? QStringLiteral("IP") : latest;
}

QString AcademicianMainFrame::evaluateCoursePrerequisites(const QString& studentNo,
                                                          const QString& courseCode,
                                                          bool& allMet) const {
    QString prereqField;
    for (const std::string& line : m_storage.getCourseList()) {
        if (line.empty() || line[0] == '#')
            continue;
        const QStringList parts = QString::fromStdString(line).split('|');
        if (parts.size() >= 6 && parts[0].trimmed() == courseCode) {
            prereqField = parts[5].trimmed();
            break;
        }
    }

    if (prereqField.isEmpty() || prereqField == "NONE") {
        allMet = true;
        return QStringLiteral("No Prerequisites");
    }

    auto isPassing = [](const QString& g) {
        return g == "AA" || g == "BA" || g == "BB" || g == "CB" ||
               g == "CC" || g == "DC" || g == "DD";
    };

    QMap<QString, QString> studentGrades;
    for (const std::string& line : m_storage.getEnrollmentsList()) {
        const QString qline = QString::fromStdString(line).trimmed();
        if (qline.isEmpty() || qline.startsWith('#'))
            continue;
        const QStringList parts = qline.split("->");
        if (parts.isEmpty() || parts[0].trimmed() != studentNo)
            continue;
        for (int i = 1; i < parts.size(); ++i) {
            const int colon = parts[i].lastIndexOf(':');
            if (colon > 0) {
                const QString c = parts[i].left(colon).trimmed();
                const QString g = parts[i].mid(colon + 1).trimmed();
                // Preserve a prior passing letter grade if one exists; otherwise store the latest status
                if (!isPassing(studentGrades.value(c)))
                    studentGrades[c] = g;
            }
        }
    }

    const QStringList reqs = prereqField.split(',', Qt::SkipEmptyParts);
    QStringList missing;
    for (const QString& rawReq : reqs) {
        const QString req = rawReq.trimmed();
        if (req.isEmpty())
            continue;
        const QString g = studentGrades.value(req);
        if (!isPassing(g)) {
            if (g.isEmpty())
                missing.append(req + QStringLiteral(" (Not Taken)"));
            else if (g == "IP" || g == "PENDING")
                missing.append(req + QStringLiteral(" (In Progress/Pending)"));
            else
                missing.append(req + QStringLiteral(" (") + g + QStringLiteral(")"));
        }
    }

    if (missing.isEmpty()) {
        allMet = true;
        return QStringLiteral("Met (") + prereqField + QStringLiteral(")");
    }

    allMet = false;
    return QStringLiteral("Missing: ") + missing.join(", ");
}

void AcademicianMainFrame::openSession(std::unique_ptr<Academician> academician) {
    m_academician = std::move(academician);
    emit summaryChanged();
    emit sessionOpened();
}

QVariantList AcademicianMainFrame::initDashboardCards() {
    if (!m_academician)
        return QVariantList{};

    const QVariantList givenCourses = viewCourseSchedule();
    const QVariantList advisees = viewAdvisees();
    const QVariantList pending = viewPendingRegistrations();

    return QVariantList{
        QVariantMap{{"title", QStringLiteral("Courses Taught")},
                    {"value", QString::number(givenCourses.size())}},
        QVariantMap{{"title", QStringLiteral("Advisee Count")},
                    {"value", QString::number(advisees.size())}},
        QVariantMap{{"title", QStringLiteral("Pending Approvals")},
                    {"value", QString::number(pending.size())}},
        QVariantMap{{"title", QStringLiteral("Term Status")},
                    {"value", m_simulationDate.activePeriodStatus()}}
    };
}

QVariantList AcademicianMainFrame::viewGeneralInfo() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    rows.append(QVariantMap{
        {"label", QStringLiteral("Academician ID")},
        {"value", QString::fromStdString(m_academician->getID())}
    });
    rows.append(QVariantMap{
        {"label", QStringLiteral("Role")},
        {"value", UiHelpers::displayRoleName(*m_academician)}
    });

    const QString raw = QString::fromStdString(m_academician->viewGeneralInfo(m_storage));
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

QVariantList AcademicianMainFrame::viewAcademicCalendar() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    const QString raw = QString::fromStdString(m_academician->viewAcademicCalendar(m_storage));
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

QVariantList AcademicianMainFrame::viewAdvisees() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    const QString raw = QString::fromStdString(m_academician->viewAdvisees(m_storage));
    if (raw.contains("not found", Qt::CaseInsensitive) || raw.contains("No advisee", Qt::CaseInsensitive))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const int openParen = line.lastIndexOf(" (");
        const int closeParen = line.lastIndexOf(')');
        if (openParen > 0 && closeParen > openParen) {
            const QString name = line.left(openParen).trimmed();
            const QString stuId = line.mid(openParen + 2, closeParen - openParen - 2).trimmed();
            rows.append(QVariantMap{
                {"studentNo", stuId},
                {"name", name},
                {"faculty", lookupStudentDepartment(stuId)}
            });
        }
    }
    return rows;
}

QVariantList AcademicianMainFrame::viewGivenCourses() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    const QString acadId = QString::fromStdString(m_academician->getID());
    QSet<QString> seen;
    for (const std::string& line : m_storage.getCourseList()) {
        if (line.empty() || line[0] == '#')
            continue;
        const QStringList parts = QString::fromStdString(line).split('|');
        if (parts.size() >= 5 && parts[4].trimmed() == acadId) {
            const QString code = parts[0].trimmed();
            if (code.isEmpty() || code == "courseCode" || seen.contains(code) || !isCourseInActiveTerm(code))
                continue;
            seen.insert(code);
            rows.append(QVariantMap{
                {"code", code},
                {"name", parts[1].trimmed()}
            });
        }
    }
    return rows;
}

QVariantList AcademicianMainFrame::viewCourseSchedule() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    const QString raw = QString::fromStdString(m_academician->viewCourseSchedule(m_storage));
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

QVariantList AcademicianMainFrame::viewExamSchedule() {
    QVariantList rows;
    if (!m_academician || !m_simulationDate.hasSemesterStarted())
        return rows;

    const QString raw = QString::fromStdString(m_academician->viewExamSchedule(m_storage));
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
            const QString typeStr = dash > 0 ? acadExamTypeLabel(left.mid(dash + 3)) : QString();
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

QVariantList AcademicianMainFrame::viewTodoList() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    const QString raw = QString::fromStdString(m_academician->viewTodoList());
    if (raw == "No pending tasks.")
        return rows;

    const QStringList lines = raw.split('\n', Qt::SkipEmptyParts);
    for (int i = 0; i < lines.size(); ++i) {
        const int dot = lines[i].indexOf(". ");
        rows.append(QVariantMap{
            {"index", i},
            {"text", dot >= 0 ? lines[i].mid(dot + 2) : lines[i]},
            {"status", QStringLiteral("Active")}
        });
    }
    return rows;
}

QVariantList AcademicianMainFrame::viewPendingRegistrations() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    const QVariantList advisees = viewAdvisees();
    for (const QVariant& item : advisees) {
        const QVariantMap adv = item.toMap();
        const QString stuNo = adv.value("studentNo").toString();
        const QString stuName = adv.value("name").toString();

        const QString rawPending = QString::fromStdString(
            m_academician->viewPendingRegistrations(stuNo.toStdString(), m_storage));
        if (rawPending.contains("No pending", Qt::CaseInsensitive) || rawPending.contains("not found", Qt::CaseInsensitive))
            continue;

        for (const QString& codeLine : rawPending.split('\n', Qt::SkipEmptyParts)) {
            const QString code = codeLine.trimmed();
            if (code.isEmpty())
                continue;
            bool prereqMet = true;
            const QString prereqText = evaluateCoursePrerequisites(stuNo, code, prereqMet);
            rows.append(QVariantMap{
                {"studentNo", stuNo},
                {"name", stuName},
                {"courseCode", code},
                {"courseName", lookupCourseName(code)},
                {"credit", lookupCourseCredit(code)},
                {"prerequisiteText", prereqText},
                {"prerequisiteMet", prereqMet}
            });
        }
    }
    return rows;
}

QVariantMap AcademicianMainFrame::approveCourseRegistration(const QString& studentNo,
                                                            const QString& courseCode,
                                                            bool approve) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};

    if (!m_simulationDate.isRegistrationApprovalOpen()) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Registration approval period is closed! Active window: ") +
                            m_simulationDate.approvalPeriodText()}
        };
    }

    const QString cleanStuNo = studentNo.trimmed();
    const QString cleanCode = courseCode.trimmed();
    const std::string stuId = cleanStuNo.toStdString();
    const std::string code = cleanCode.toStdString();

    if (approve) {
        // Prerequisite check
        bool prereqMet = true;
        const QString prereqText = evaluateCoursePrerequisites(cleanStuNo, cleanCode, prereqMet);
        if (!prereqMet) {
            return QVariantMap{
                {"ok", false},
                {"message", QStringLiteral("Cannot approve: prerequisites not met (") + prereqText + QStringLiteral(").")}
            };
        }

        // Quota check (currently enrolled IP student count)
        int quota = 0;
        for (const std::string& cline : m_storage.getCourseList()) {
            if (cline.empty() || cline[0] == '#')
                continue;
            const QStringList cparts = QString::fromStdString(cline).split('|');
            if (cparts.size() >= 4 && cparts[0].trimmed() == cleanCode) {
                quota = cparts[3].trimmed().toInt();
                break;
            }
        }
        if (quota > 0) {
            int activeEnrolled = 0;
            for (const std::string& eline : m_storage.getEnrollmentsList()) {
                const QString qeline = QString::fromStdString(eline).trimmed();
                if (qeline.isEmpty() || qeline.startsWith('#'))
                    continue;
                const QStringList eparts = qeline.split("->");
                for (int i = 1; i < eparts.size(); ++i) {
                    const int colon = eparts[i].lastIndexOf(':');
                    if (colon > 0 && eparts[i].left(colon).trimmed() == cleanCode &&
                        eparts[i].mid(colon + 1).trimmed() == "IP") {
                        ++activeEnrolled;
                    }
                }
            }
            if (activeEnrolled >= quota) {
                return QVariantMap{
                    {"ok", false},
                    {"message", QStringLiteral("Cannot approve: course quota is full (") +
                                    QString::number(activeEnrolled) + "/" + QString::number(quota) + QStringLiteral(").")}
                };
            }
        }
    }

    // Ensure academicianId and targetStudentId are bound to this exact student before approving/rejecting
    m_academician->viewPendingRegistrations(stuId, m_storage);

    const bool ok = approve
                        ? m_academician->approveCourseRegistration(stuId, code, m_storage)
                        : m_academician->rejectCourseRegistration(stuId, code, m_storage);
    if (approve && ok)
        clearStudentCourseGradesAndAttendance(m_storage, stuId, code);

    emit summaryChanged();

    if (!ok)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Could not update registration.")}};

    emit dataUpdated();
    return QVariantMap{
        {"ok", true},
        {"message", studentNo + " — " + courseCode + " registration " +
                        (approve ? QStringLiteral("approved.") : QStringLiteral("rejected."))}
    };
}

QVariantList AcademicianMainFrame::viewCourseRoster(const QString& courseCode) {
    QVariantList rows;
    if (!m_academician || courseCode.trimmed().isEmpty())
        return rows;

    const QString code = courseCode.trimmed();
    const QString rawClass = QString::fromStdString(
        m_academician->viewClassList(code.toStdString(), m_storage));
    if (rawClass.contains("not found", Qt::CaseInsensitive) || rawClass.contains("No active students", Qt::CaseInsensitive))
        return rows;

    auto parseScoreMap = [](const QString& raw) {
        QMap<QString, QString> map;
        if (raw.contains("not authorized", Qt::CaseInsensitive) || raw.contains("No grades", Qt::CaseInsensitive))
            return map;
        for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
            const QStringList parts = line.split('|');
            if (parts.size() >= 2) {
                bool ok = false;
                const double val = parts[1].trimmed().toDouble(&ok);
                map[parts[0].trimmed()] = ok ? QString::number(val, 'f', 0) : parts[1].trimmed();
            }
        }
        return map;
    };

    const QMap<QString, QString> midMap = parseScoreMap(
        QString::fromStdString(m_academician->viewCourseGrades(code.toStdString(), "midterm", m_storage)));
    const QMap<QString, QString> quizMap = parseScoreMap(
        QString::fromStdString(m_academician->viewCourseGrades(code.toStdString(), "quiz", m_storage)));
    const QMap<QString, QString> labMap = parseScoreMap(
        QString::fromStdString(m_academician->viewCourseGrades(code.toStdString(), "lab", m_storage)));
    const QMap<QString, QString> hwMap = parseScoreMap(
        QString::fromStdString(m_academician->viewCourseGrades(code.toStdString(), "homework", m_storage)));
    const QMap<QString, QString> projMap = parseScoreMap(
        QString::fromStdString(m_academician->viewCourseGrades(code.toStdString(), "project", m_storage)));
    const QMap<QString, QString> finMap = parseScoreMap(
        QString::fromStdString(m_academician->viewCourseGrades(code.toStdString(), "final", m_storage)));

    QMap<QString, int> attMap;
    const QString rawAtt = QString::fromStdString(
        m_academician->viewCourseAttendance(code.toStdString(), m_storage));
    if (!rawAtt.contains("not authorized", Qt::CaseInsensitive) && !rawAtt.contains("not found", Qt::CaseInsensitive)) {
        for (const QString& line : rawAtt.split('\n', Qt::SkipEmptyParts)) {
            const QStringList parts = line.split('|');
            if (parts.size() >= 2) {
                const int colon = parts[1].indexOf(':');
                const int val = (colon >= 0 ? parts[1].mid(colon + 1) : parts[1]).trimmed().toInt();
                attMap[parts[0].trimmed()] = val;
            }
        }
    }

    for (const QString& line : rawClass.split('\n', Qt::SkipEmptyParts)) {
        const int openParen = line.lastIndexOf(" (");
        const int closeParen = line.lastIndexOf(')');
        if (openParen > 0 && closeParen > openParen) {
            const QString name = line.left(openParen).trimmed();
            const QString stuNo = line.mid(openParen + 2, closeParen - openParen - 2).trimmed();

            const QString mid = midMap.value(stuNo, "");
            const QString quiz = quizMap.value(stuNo, "");
            const QString lab = labMap.value(stuNo, "");
            const QString hw = hwMap.value(stuNo, "");
            const QString proj = projMap.value(stuNo, "");
            const QString fin = finMap.value(stuNo, "");

            QMap<QString, QString> scoreMap;
            if (!mid.isEmpty()) scoreMap["midterm"] = mid;
            if (!quiz.isEmpty()) scoreMap["quiz"] = quiz;
            if (!lab.isEmpty()) scoreMap["lab"] = lab;
            if (!hw.isEmpty()) scoreMap["homework"] = hw;
            if (!proj.isEmpty()) scoreMap["project"] = proj;
            if (!fin.isEmpty()) scoreMap["final"] = fin;

            bool allPresent = false;
            const double avgVal = CourseGradingConfig::calculateWeightedAverage(
                code, scoreMap, true, allPresent);

            QString avg = "-";
            QString letter = lookupEnrollmentLetter(stuNo, code);
            if (allPresent) {
                avg = QString::number(avgVal, 'f', 1);
                if (letter == "IP" || letter.isEmpty())
                    letter = calcPreviewLetter(avgVal, gradeBoundaries(code));
            }

            rows.append(QVariantMap{
                {"studentNo", stuNo},
                {"name", name},
                {"midterm", mid},
                {"quiz", quiz},
                {"lab", lab},
                {"homework", hw},
                {"project", proj},
                {"finalExam", fin},
                {"average", avg},
                {"letter", letter},
                {"absentHours", attMap.value(stuNo, 0)},
                {"totalHours", 42}
            });
        }
    }
    return rows;
}

QVariantMap AcademicianMainFrame::enterGrades(const QString& studentNo,
                                              const QString& courseCode,
                                              const QVariantMap& scores) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};

    if (!m_simulationDate.hasSemesterStarted()) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Grade entry is not open yet. Semester starts: ") +
                            m_simulationDate.semesterStartText()}
        };
    }

    if (scores.isEmpty()) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Enter at least one grade to save.")}
        };
    }

    const QList<CourseGradingConfig::GradeComponent> comps =
        CourseGradingConfig::componentsForCourse(courseCode);

    // Validate all scores first; if any score is invalid, save none
    QList<QPair<CourseGradingConfig::GradeComponent, double>> validEntries;
    for (const CourseGradingConfig::GradeComponent& comp : comps) {
        if (!scores.contains(comp.key))
            continue;

        if (comp.key == "midterm" && !m_simulationDate.isMidtermPeriodStarted()) {
            return QVariantMap{
                {"ok", false},
                {"message", QStringLiteral("Midterm grade entry is not open yet. Midterm starts: ") +
                                m_simulationDate.midtermStartText()}
            };
        }
        if (comp.key == "final" && !m_simulationDate.isFinalPeriodStarted()) {
            return QVariantMap{
                {"ok", false},
                {"message", QStringLiteral("Final grade entry is not open yet. Final starts: ") +
                                m_simulationDate.finalStartText()}
            };
        }

        bool okNum = false;
        const double val = scores.value(comp.key).toDouble(&okNum);
        if (!okNum || !std::isfinite(val) || val < 0.0 || val > 100.0) {
            return QVariantMap{
                {"ok", false},
                {"message", comp.label + QStringLiteral(" grade must be between 0 and 100.")}
            };
        }
        validEntries.append({comp, val});
    }

    if (validEntries.isEmpty()) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("No valid grade components found for this course.")}
        };
    }

    QStringList savedLabels;
    for (const auto& entry : validEntries) {
        if (!m_academician->enterOrUpdateGrade(
                courseCode.toStdString(),
                entry.first.key.toStdString(),
                studentNo.toStdString(),
                entry.second,
                m_storage)) {
            return QVariantMap{
                {"ok", false},
                {"message", entry.first.label + QStringLiteral(" grade could not be saved (permission or enrollment error).")}
            };
        }
        savedLabels.append(entry.first.label);
    }

    return QVariantMap{
        {"ok", true},
        {"message", studentNo + QStringLiteral(" — ") +
                        savedLabels.join(", ") + QStringLiteral(" grades saved.")}
    };
}

QVariantMap AcademicianMainFrame::assignLetterGrade(const QString& studentNo,
                                                    const QString& courseCode,
                                                    const QString& letterGrade) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};

    if (!m_simulationDate.isFinalPeriodStarted()) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Letter grades can be assigned after finals start: ") +
                            m_simulationDate.finalStartText()}
        };
    }

    if (m_academician->assignLetterGrade(
            studentNo.toStdString(), courseCode.toStdString(), letterGrade.trimmed().toStdString(), m_storage)) {
        return QVariantMap{
            {"ok", true},
            {"message", studentNo + QStringLiteral(" — ") + courseCode + QStringLiteral(" letter grade (") +
                            letterGrade.trimmed() + QStringLiteral(") finalized.")}
        };
    }
    return QVariantMap{{"ok", false}, {"message", QStringLiteral("Could not assign letter grade.")}};
}
QList<int> AcademicianMainFrame::gradeBoundaries(const QString& courseCode) const {
    for (const std::string& line : m_storage.getGradeBoundariesList()) {
        const QStringList parts = QString::fromStdString(line).trimmed().split('|');
        if (parts.size() == 9 && parts[0] == courseCode) {
            QList<int> limits;
            for (int i = 1; i < parts.size(); ++i)
                limits.append(parts[i].toInt());
            return limits;
        }
    }
    return {90, 85, 75, 65, 55, 50, 45, 40};
}

QVariantMap AcademicianMainFrame::setGradeBoundaries(const QString& courseCode,
                                                     const QList<int>& limits) {
    bool teaches = false;
    for (const QVariant& item : viewGivenCourses()) {
        if (item.toMap().value("code").toString() == courseCode)
            teaches = true;
    }
    if (!teaches || limits.size() != 8)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("You cannot change this course.")}};

    for (int i = 0; i < limits.size(); ++i) {
        if (limits[i] < 0 || limits[i] > 100 || (i > 0 && limits[i] >= limits[i - 1]))
            return QVariantMap{{"ok", false},
                               {"message", QStringLiteral("Boundaries must decrease from AA to FD.")}};
    }

    QString record = courseCode;
    for (int limit : limits)
        record += "|" + QString::number(limit);

    std::vector<std::string>& list = m_storage.getGradeBoundariesList();
    const std::vector<std::string> original = list;
    const std::string prefix = courseCode.toStdString() + "|";
    bool replaced = false;
    for (std::string& line : list) {
        if (line.rfind(prefix, 0) == 0) {
            line = record.toStdString();
            replaced = true;
        }
    }
    if (!replaced)
        list.push_back(record.toStdString());

    if (!m_storage.updateFile("data/grade_boundaries.txt")) {
        list = original;
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Could not save boundaries.")}};
    }
    return QVariantMap{{"ok", true}, {"message", courseCode + QStringLiteral(" grade boundaries saved.")}};
}

QVariantMap AcademicianMainFrame::finalizeCourseGrades(const QString& courseCode) {
    const QVariantList roster = viewCourseRoster(courseCode);
    if (roster.isEmpty())
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("No students to finalize.")}};

    // Verify that all students have complete scores before finalizing
    for (const QVariant& item : roster) {
        if (item.toMap().value("average").toString() == "-")
            return QVariantMap{{"ok", false}, {"message", QStringLiteral("Some students have missing scores.")}};
    }

    for (const QVariant& item : roster) {
        const QVariantMap m = item.toMap();
        const QVariantMap res = assignLetterGrade(m.value("studentNo").toString(), courseCode,
                                                  m.value("letter").toString());
        if (!res.value("ok").toBool())
            return res;
    }
    return QVariantMap{{"ok", true},
                       {"message", courseCode + QStringLiteral(" letter grades finalized for ") +
                                       QString::number(roster.size()) + QStringLiteral(" student(s).")}};
}
QVariantMap AcademicianMainFrame::recordAttendance(const QString& studentNo,
                                                   const QString& courseCode,
                                                   int hours) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};

    if (!m_simulationDate.isSemesterActive()) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Attendance can only be recorded during the active term (") +
                            m_simulationDate.activePeriodStatus() + QStringLiteral(").")}
        };
    }

    if (hours == 0)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Please enter a non-zero hour change (e.g. +2 or -2).")}};

    int currentAbsent = 0;
    const QString rawAtt = QString::fromStdString(
        m_academician->viewCourseAttendance(courseCode.toStdString(), m_storage));
    if (!rawAtt.contains("not authorized", Qt::CaseInsensitive) && !rawAtt.contains("not found", Qt::CaseInsensitive)) {
        for (const QString& line : rawAtt.split('\n', Qt::SkipEmptyParts)) {
            const QStringList parts = line.split('|');
            if (parts.size() >= 2 && parts[0].trimmed() == studentNo) {
                const int colon = parts[1].indexOf(':');
                currentAbsent = (colon >= 0 ? parts[1].mid(colon + 1) : parts[1]).trimmed().toInt();
                break;
            }
        }
    }

    const int newTotal = currentAbsent + hours;
    if (newTotal < 0) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Total absences cannot be below 0 (current: ") +
                            QString::number(currentAbsent) + QStringLiteral(" hours).")}
        };
    }
    if (newTotal > 42) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Total absences cannot exceed 42 hours (current: ") +
                            QString::number(currentAbsent) + QStringLiteral(" hours).")}
        };
    }
    if (m_academician->recordOrUpdateAttendance(
            courseCode.toStdString(), studentNo.toStdString(), newTotal, m_storage)) {
        return QVariantMap{
            {"ok", true},
            {"message", studentNo + QStringLiteral(" — attendance updated (Total: ") +
                            QString::number(newTotal) + QStringLiteral(" hours).")}
        };
    }
    return QVariantMap{{"ok", false}, {"message", QStringLiteral("Could not save attendance.")}};
}

QVariantMap AcademicianMainFrame::changePassword(const QString& oldPass, const QString& newPass) {
    if (!m_academician)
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

    if (m_academician->changePassword(oldPass.toStdString(), newPass.toStdString(), m_storage)) {
        m_academician->setPassword(newPass.toStdString());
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

QVariantMap AcademicianMainFrame::addTodo(const QString& task) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};
    const QString trimmed = task.trimmed();
    if (trimmed.isEmpty())
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Please enter a non-empty task.")}};
    m_academician->addTodoTask(trimmed.toStdString());
    return QVariantMap{{"ok", true}, {"message", QStringLiteral("Task added.")}};
}

QVariantMap AcademicianMainFrame::removeTodo(int index) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Session not found.")}};
    if (m_academician->removeTodoTask(index))
        return QVariantMap{{"ok", true}, {"message", QStringLiteral("Task deleted.")}};
    return QVariantMap{{"ok", false}, {"message", QStringLiteral("Could not delete task.")}};
}

void AcademicianMainFrame::logout() {
    m_academician.reset();
    emit summaryChanged();
    emit logoutRequested();
}
