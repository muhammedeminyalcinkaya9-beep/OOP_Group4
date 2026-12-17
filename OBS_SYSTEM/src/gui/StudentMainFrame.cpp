#include "StudentMainFrame.h"
#include <QMap>
#include <QSet>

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
    if (t == "midterm") return QStringLiteral("Vize");
    if (t == "final") return QStringLiteral("Final");
    if (t == "lab") return QStringLiteral("Lab");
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
        return QStringLiteral("Ders kayıt dönemi AKTİF (") + period + QStringLiteral(") — Uygun derslere kayıt talebi gönderebilirsiniz.");
    return QStringLiteral("Ders kayıt dönemi KAPALI (Aktif aralık: ") + period +
           QStringLiteral(") — Sol alttan Simülasyon Tarihini değiştirerek açabilirsiniz.");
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
                return parts[i].mid(colon + 1).trimmed();
        }
    }
    return QString();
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

    const QString generalInfo = QString::fromStdString(
        m_student->viewGeneralInfo(m_storage, m_simulationDate.currentDate().year()));
    const QString fallbackId = QString::fromStdString(m_student->getID());
    m_studentDisplayName = extractPrefixedValue(generalInfo, "Ad Soyad:", fallbackId);
    m_activeCoursesText = extractPrefixedValue(generalInfo, "Aktif Ders Sayisi:", "0");

    const double agno = m_student->calculateAgno(m_storage);
    m_agnoText = QString::number(agno, 'f', 2);

    const QString transcript = QString::fromStdString(m_student->viewTranscript(m_storage));
    m_totalCreditsText = extractPrefixedValue(transcript, "Toplam kredi:", "0");

    const QString attendance = QString::fromStdString(m_student->viewAttendance(m_storage));
    int totalAbsences = 0;
    for (const QString& line : attendance.split('\n', Qt::SkipEmptyParts)) {
        const int idx = line.indexOf("Devamsizlik:");
        if (idx >= 0) {
            bool ok = false;
            const int count = line.mid(idx + QStringLiteral("Devamsizlik:").size()).trimmed().toInt(&ok);
            if (ok && count > 0)
                totalAbsences += count;
        }
    }
    m_totalAbsencesText = QString::number(totalAbsences);
    emit summaryChanged();
}

void StudentMainFrame::refreshTodoItems() {
    m_todoItems.clear();
    if (m_student) {
        const QString raw = QString::fromStdString(m_student->viewTodoList());
        if (raw != "Yapilacak gorev yok.") {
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
        QVariantMap{{"title", QStringLiteral("Genel Ortalama (AGNO)")}, {"value", m_agnoText}},
        QVariantMap{{"title", QStringLiteral("Tamamlanan Kredi")}, {"value", m_totalCreditsText}},
        QVariantMap{{"title", QStringLiteral("Aktif Ders Sayısı")}, {"value", m_activeCoursesText}},
        QVariantMap{{"title", QStringLiteral("Toplam Devamsızlık (Saat)")}, {"value", m_totalAbsencesText}}
    };
}

QVariantList StudentMainFrame::viewGeneralInfo() {
    QVariantList rows;
    if (!m_student)
        return rows;

    rows.append(QVariantMap{
        {"label", QStringLiteral("Öğrenci Numarası")},
        {"value", QString::fromStdString(m_student->getID())}
    });

    const QString raw = QString::fromStdString(
        m_student->viewGeneralInfo(m_storage, m_simulationDate.currentDate().year()));
    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const int colon = line.indexOf(':');
        if (colon > 0) {
            QString key = line.left(colon).trimmed();
            if (key == "Bolum") key = QStringLiteral("Bölüm");
            else if (key == "Sinif") key = QStringLiteral("Sınıf");
            else if (key == "Aktif Ders Sayisi") key = QStringLiteral("Aktif Ders Sayısı");
            rows.append(QVariantMap{
                {"label", key},
                {"value", line.mid(colon + 1).trimmed()}
            });
        }
    }

    rows.append(QVariantMap{
        {"label", QStringLiteral("Simülasyon Tarihi / Dönem")},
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
    if (raw.contains("bulunamadi"))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const int colon = line.indexOf(':');
        if (colon > 0) {
            QString key = line.left(colon).trimmed();
            if (key == "Danisman") key = QStringLiteral("Danışman");
            else if (key == "Bolum") key = QStringLiteral("Bölüm");
            rows.append(QVariantMap{
                {"label", key},
                {"value", line.mid(colon + 1).trimmed()}
            });
        }
    }
    if (!m_student->getAdvisorID().empty() && m_student->getAdvisorID() != "-") {
        rows.append(QVariantMap{
            {"label", QStringLiteral("Danışman Sicil No")},
            {"value", QString::fromStdString(m_student->getAdvisorID())}
        });
    }
    return rows;
}

QVariantList StudentMainFrame::viewCourseSchedule() {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString raw = QString::fromStdString(m_student->viewCourseSchedule(m_storage));
    if (raw.contains("bulunamadi"))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const QStringList parts = line.split('|');
        if (parts.size() >= 4) {
            const QString code = parts[0].trimmed();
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
    if (!m_student)
        return rows;

    const QString raw = QString::fromStdString(m_student->viewExamSchedule(m_storage));
    if (raw.contains("bulunamadi"))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const QStringList parts = line.split('|');
        if (parts.size() >= 3) {
            const QString left = parts[0].trimmed();
            const int dash = left.indexOf(" - ");
            const QString code = dash > 0 ? left.left(dash).trimmed() : left;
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
    if (!m_student)
        return rows;

    const std::vector<std::string> activeCodes = m_student->getActiveCourseCodes(m_storage);
    QMap<QString, QMap<QString, QString>> gradeMap;

    const QString rawGrades = QString::fromStdString(m_student->viewGrades(m_storage));
    if (!rawGrades.contains("bulunamadi") && !rawGrades.contains("girilmemis")) {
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

    for (const std::string& stdCode : activeCodes) {
        const QString code = QString::fromStdString(stdCode);
        const QString mid = gradeMap[code].value("midterm", "-");
        const QString fin = gradeMap[code].value("final", "-");
        bool okMid = false, okFin = false;
        const double midVal = mid.toDouble(&okMid);
        const double finVal = fin.toDouble(&okFin);
        QString avg = "-";
        if (okMid && okFin)
            avg = QString::number(midVal * 0.4 + finVal * 0.6, 'f', 1);

        const QString enrollLetter = lookupStudentEnrollmentGrade(code);
        rows.append(QVariantMap{
            {"code", code},
            {"name", lookupCourseName(code)},
            {"midterm", mid},
            {"finalExam", fin},
            {"average", avg},
            {"letter", enrollLetter.isEmpty() ? QStringLiteral("IP") : enrollLetter}
        });
    }
    return rows;
}

QVariantList StudentMainFrame::viewSemesterGPA() {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString raw = QString::fromStdString(m_student->viewSemesterGpas(m_storage));
    if (!raw.contains("hesaplanamiyor") && !raw.contains("bulunamadi")) {
        for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
            const int colon = line.indexOf(':');
            if (colon > 0) {
                bool ok = false;
                const double val = line.mid(colon + 1).trimmed().toDouble(&ok);
                rows.append(QVariantMap{
                    {"label", line.left(colon).trimmed()},
                    {"value", ok ? QString::number(val, 'f', 2) : line.mid(colon + 1).trimmed()}
                });
            }
        }
    }

    refreshSummaryStats();
    rows.append(QVariantMap{
        {"label", QStringLiteral("Tamamlanan Kredi")},
        {"value", m_totalCreditsText}
    });
    rows.append(QVariantMap{
        {"label", QStringLiteral("Genel Akademik Ortalama (AGNO)")},
        {"value", m_agnoText}
    });
    return rows;
}

QVariantList StudentMainFrame::viewTranscript() {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString raw = QString::fromStdString(m_student->viewTranscript(m_storage));
    if (raw.contains("bulunamadi"))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        if (line.startsWith("Toplam kredi:") || line.startsWith("AGNO:"))
            continue;
        const QStringList parts = line.split('|');
        if (parts.size() >= 3) {
            const QString code = parts[0].trimmed();
            const QString letter = parts[1].trimmed();
            QString creditStr = parts[2].trimmed();
            creditStr.remove("kredi");
            const double pts = letterToPoints(letter);
            rows.append(QVariantMap{
                {"term", QStringLiteral("Tamamlandı")},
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

QVariantList StudentMainFrame::viewAttendance() {
    QVariantList rows;
    if (!m_student)
        return rows;

    const QString raw = QString::fromStdString(m_student->viewAttendance(m_storage));
    if (raw.contains("bulunamadi"))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const QStringList parts = line.split('|');
        if (parts.size() >= 2) {
            const QString code = parts[0].trimmed();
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
            {"status", QStringLiteral("Aktif")}
        });
    }
    return rows;
}

QVariantList StudentMainFrame::availableCourseRows() {
    QVariantList rows;
    if (!m_student)
        return rows;

    QSet<QString> availableCodes;
    const QString rawAvail = QString::fromStdString(m_student->viewAvailableCourses(m_storage));
    if (rawAvail != "Alinabilecek ders bulunamadi.") {
        for (const QString& line : rawAvail.split('\n', Qt::SkipEmptyParts)) {
            const int dash = line.indexOf(" - ");
            if (dash > 0)
                availableCodes.insert(line.left(dash).trimmed());
        }
    }

    QSet<QString> pendingCodes;
    const QString rawPending = QString::fromStdString(m_student->viewPendingCourses(m_storage));
    if (rawPending != "Onay bekleyen ders bulunamadi.") {
        for (const QString& line : rawPending.split('\n', Qt::SkipEmptyParts))
            pendingCodes.insert(line.trimmed());
    }

    const bool regOpen = m_simulationDate.isCourseRegistrationOpen();

    for (const std::string& rawCourse : m_storage.getCourseList()) {
        if (rawCourse.empty() || rawCourse[0] == '#')
            continue;
        const QString qline = QString::fromStdString(rawCourse).trimmed();
        const QStringList parts = qline.split('|');
        if (parts.size() < 5 || parts[0].trimmed() == "dersKodu" || qline.startsWith("On kosul"))
            continue;

        const QString code = parts[0].trimmed();
        const QString name = parts[1].trimmed();
        const QString credit = parts[2].trimmed();
        const QString instructor = lookupCourseInstructorName(code);
        const QString enrollStatus = lookupStudentEnrollmentGrade(code);

        QString statusText;
        bool canReg = false;
        if (pendingCodes.contains(code) || enrollStatus == "PENDING") {
            statusText = QStringLiteral("Onay Bekliyor");
        } else if (enrollStatus == "IP") {
            statusText = QStringLiteral("Aktif Kayıtlı");
        } else if (!enrollStatus.isEmpty() && enrollStatus != "FF" && enrollStatus != "FD") {
            statusText = QStringLiteral("Geçildi (") + enrollStatus + ")";
        } else if (availableCodes.contains(code)) {
            statusText = regOpen ? QStringLiteral("Alınabilir") : QStringLiteral("Kayıt Kapalı");
            canReg = regOpen;
        } else {
            statusText = QStringLiteral("Ön Koşul / Kontenjan");
        }

        rows.append(QVariantMap{
            {"code", code},
            {"name", name},
            {"credit", credit},
            {"instructor", instructor},
            {"status", statusText},
            {"canRegister", canReg}
        });
    }
    return rows;
}

QVariantMap StudentMainFrame::registerCourse(const QString& courseCode) {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};

    if (!m_simulationDate.isCourseRegistrationOpen()) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Ders kayıt dönemi kapalı! Aktif aralık: ") +
                            m_simulationDate.registrationPeriodText() +
                            QStringLiteral(". Sol alttan Simülasyon Tarihini değiştirerek açabilirsiniz.")}
        };
    }

    const QString trimmed = courseCode.trimmed();
    m_student->viewAvailableCourses(m_storage);
    if (!m_student->addCourseToSelection(trimmed.toStdString())) {
        return QVariantMap{
            {"ok", false},
            {"message", trimmed + QStringLiteral(" dersi seçilemedi (ön koşul, kontenjan veya mevcut kayıt).")}
        };
    }

    if (!m_student->submitCourseRegistration(m_storage)) {
        return QVariantMap{
            {"ok", false},
            {"message", trimmed + QStringLiteral(" ders kaydı gönderilemedi.")}
        };
    }

    refreshSummaryStats();
    emit dataUpdated();
    return QVariantMap{
        {"ok", true},
        {"message", trimmed + QStringLiteral(" dersi danışman onayına (PENDING) gönderildi.")}
    };
}

QVariantMap StudentMainFrame::changePassword(const QString& oldPass, const QString& newPass) {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};

    if (oldPass == newPass) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Yeni şifre mevcut şifreyle aynı olamaz.")}
        };
    }

    if (m_student->changePassword(oldPass.toStdString(), newPass.toStdString(), m_storage)) {
        m_student->setPassword(newPass.toStdString());
        return QVariantMap{
            {"ok", true},
            {"message", QStringLiteral("Şifreniz başarıyla güncellendi ve kaydedildi.")}
        };
    }
    return QVariantMap{
        {"ok", false},
        {"message", QStringLiteral("Mevcut şifre hatalı veya güncelleme kaydedilemedi.")}
    };
}

QVariantMap StudentMainFrame::addTodo(const QString& task) {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};
    const QString trimmed = task.trimmed();
    if (trimmed.isEmpty())
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Lütfen boş olmayan bir görev yazın.")}};
    m_student->addTodoTask(trimmed.toStdString());
    refreshTodoItems();
    return QVariantMap{{"ok", true}, {"message", QStringLiteral("Görev eklendi.")}};
}

QVariantMap StudentMainFrame::removeTodo(int index) {
    if (!m_student)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};
    if (m_student->removeTodoTask(index)) {
        refreshTodoItems();
        return QVariantMap{{"ok", true}, {"message", QStringLiteral("Görev silindi.")}};
    }
    return QVariantMap{{"ok", false}, {"message", QStringLiteral("Görev silinemedi.")}};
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
