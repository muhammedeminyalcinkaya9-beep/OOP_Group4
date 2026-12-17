#include "AcademicianMainFrame.h"
#include <QMap>
#include <QSet>
#include <QStringList>

namespace {
QString calcPreviewLetter(double avg) {
    if (avg >= 90.0) return QStringLiteral("AA");
    if (avg >= 85.0) return QStringLiteral("BA");
    if (avg >= 75.0) return QStringLiteral("BB");
    if (avg >= 65.0) return QStringLiteral("CB");
    if (avg >= 55.0) return QStringLiteral("CC");
    if (avg >= 50.0) return QStringLiteral("DC");
    if (avg >= 45.0) return QStringLiteral("DD");
    return QStringLiteral("FF");
}

QString acadExamTypeLabel(const QString& rawType) {
    const QString t = rawType.trimmed().toLower();
    if (t == "midterm") return QStringLiteral("Vize");
    if (t == "final") return QStringLiteral("Final");
    if (t == "lab") return QStringLiteral("Lab");
    return rawType.trimmed();
}
} // namespace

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
                return parts[i].mid(colon + 1).trimmed();
        }
    }
    return QStringLiteral("IP");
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
        QVariantMap{{"title", QStringLiteral("Verilen Ders Sayısı")},
                    {"value", QString::number(givenCourses.size())}},
        QVariantMap{{"title", QStringLiteral("Danışman Öğrenci Sayısı")},
                    {"value", QString::number(advisees.size())}},
        QVariantMap{{"title", QStringLiteral("Bekleyen Kayıt Onayı")},
                    {"value", QString::number(pending.size())}},
        QVariantMap{{"title", QStringLiteral("Dönem Durumu")},
                    {"value", m_simulationDate.activePeriodStatus()}}
    };
}

QVariantList AcademicianMainFrame::viewGeneralInfo() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    rows.append(QVariantMap{
        {"label", QStringLiteral("Sicil Numarası")},
        {"value", QString::fromStdString(m_academician->getID())}
    });

    const QString raw = QString::fromStdString(m_academician->viewGeneralInfo(m_storage));
    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const int colon = line.indexOf(':');
        if (colon > 0) {
            QString key = line.left(colon).trimmed();
            if (key == "Bolum") key = QStringLiteral("Bölüm");
            else if (key == "Verdigi Ders Sayisi") key = QStringLiteral("Verdiği Ders Sayısı");
            else if (key == "Danisman Oldugu Ogrenci Sayisi") key = QStringLiteral("Danışman Öğrenci Sayısı");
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
    if (raw.contains("bulunamadi"))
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
            if (code.isEmpty() || code == "dersKodu" || seen.contains(code))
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

QVariantList AcademicianMainFrame::viewExamSchedule() {
    QVariantList rows;
    if (!m_academician)
        return rows;

    const QString raw = QString::fromStdString(m_academician->viewExamSchedule(m_storage));
    if (raw.contains("bulunamadi"))
        return rows;

    for (const QString& line : raw.split('\n', Qt::SkipEmptyParts)) {
        const QStringList parts = line.split('|');
        if (parts.size() >= 3) {
            const QString left = parts[0].trimmed();
            const int dash = left.indexOf(" - ");
            const QString code = dash > 0 ? left.left(dash).trimmed() : left;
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
    if (raw == "Yapilacak gorev yok.")
        return rows;

    const QStringList lines = raw.split('\n', Qt::SkipEmptyParts);
    for (int i = 0; i < lines.size(); ++i) {
        const int dot = lines[i].indexOf(". ");
        rows.append(QVariantMap{
            {"index", i + 1},
            {"text", dot >= 0 ? lines[i].mid(dot + 2) : lines[i]},
            {"status", QStringLiteral("Aktif")}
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
        if (rawPending.contains("yok") || rawPending.contains("bulunamadi"))
            continue;

        for (const QString& codeLine : rawPending.split('\n', Qt::SkipEmptyParts)) {
            const QString code = codeLine.trimmed();
            if (code.isEmpty())
                continue;
            rows.append(QVariantMap{
                {"studentNo", stuNo},
                {"name", stuName},
                {"courseCode", code},
                {"courseName", lookupCourseName(code)},
                {"credit", lookupCourseCredit(code)}
            });
        }
    }
    return rows;
}

QVariantMap AcademicianMainFrame::approveCourseRegistration(const QString& studentNo,
                                                            const QString& courseCode,
                                                            bool approve) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};

    const std::string stuId = studentNo.trimmed().toStdString();
    const std::string code = courseCode.trimmed().toStdString();

    // Ensure academicianId and targetStudentId are bound to this exact student before approving/rejecting
    m_academician->viewPendingRegistrations(stuId, m_storage);

    const bool ok = approve
                        ? m_academician->approveCourseRegistration(stuId, code, m_storage)
                        : m_academician->rejectCourseRegistration(stuId, code, m_storage);
    emit summaryChanged();

    if (!ok)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Kayıt işlemi güncellenemedi.")}};

    emit dataUpdated();
    return QVariantMap{
        {"ok", true},
        {"message", studentNo + " numaralı öğrencinin " + courseCode + " ders kaydı " +
                        (approve ? QStringLiteral("onaylandı.") : QStringLiteral("reddedildi."))}
    };
}

QVariantList AcademicianMainFrame::viewCourseRoster(const QString& courseCode) {
    QVariantList rows;
    if (!m_academician || courseCode.trimmed().isEmpty())
        return rows;

    const QString code = courseCode.trimmed();
    const QString rawClass = QString::fromStdString(
        m_academician->viewClassList(code.toStdString(), m_storage));
    if (rawClass.contains("bulunamadi"))
        return rows;

    auto parseScoreMap = [](const QString& raw) {
        QMap<QString, QString> map;
        if (raw.contains("yetkiniz yok") || raw.contains("not girilmemis"))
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
    const QMap<QString, QString> finMap = parseScoreMap(
        QString::fromStdString(m_academician->viewCourseGrades(code.toStdString(), "final", m_storage)));

    QMap<QString, int> attMap;
    const QString rawAtt = QString::fromStdString(
        m_academician->viewCourseAttendance(code.toStdString(), m_storage));
    if (!rawAtt.contains("yetkiniz yok") && !rawAtt.contains("bulunamadi")) {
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
            const QString fin = finMap.value(stuNo, "");
            bool okMid = false, okFin = false;
            const double midVal = mid.toDouble(&okMid);
            const double finVal = fin.toDouble(&okFin);
            QString avg = "-";
            QString letter = lookupEnrollmentLetter(stuNo, code);
            if (okMid && okFin) {
                const double avgVal = midVal * 0.4 + finVal * 0.6;
                avg = QString::number(avgVal, 'f', 1);
                if (letter == "IP" || letter.isEmpty())
                    letter = calcPreviewLetter(avgVal);
            }

            rows.append(QVariantMap{
                {"studentNo", stuNo},
                {"name", name},
                {"midterm", mid},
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
                                              double midterm,
                                              double finalExam) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};

    const bool hasMid = (midterm >= 0.0);
    const bool hasFin = (finalExam >= 0.0);
    if (!hasMid && !hasFin) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Lütfen en az bir not (vize veya final) girin.")}
        };
    }

    const std::string code = courseCode.trimmed().toStdString();
    const std::string stuId = studentNo.trimmed().toStdString();
    m_academician->viewCourseGrades(code, hasMid ? "midterm" : "final", m_storage);

    bool okMid = true;
    bool okFin = true;
    if (hasMid)
        okMid = m_academician->enterOrUpdateGrade(code, "midterm", stuId, midterm, m_storage);
    if (hasFin)
        okFin = m_academician->enterOrUpdateGrade(code, "final", stuId, finalExam, m_storage);

    if (okMid && okFin) {
        QString label = (hasMid && hasFin)
                            ? QStringLiteral("vize ve final notu")
                            : (hasMid ? QStringLiteral("vize notu") : QStringLiteral("final notu"));
        return QVariantMap{
            {"ok", true},
            {"message", studentNo + QStringLiteral(" numaralı öğrencinin ") + label + QStringLiteral(" kaydedildi.")}
        };
    }
    return QVariantMap{
        {"ok", false},
        {"message", QStringLiteral("Not kaydedilemedi (yetki veya geçersiz not aralığı).")}
    };
}

QVariantMap AcademicianMainFrame::assignLetterGrade(const QString& studentNo,
                                                    const QString& courseCode,
                                                    const QString& letterGrade) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};

    if (m_academician->assignLetterGrade(
            studentNo.toStdString(), courseCode.toStdString(), letterGrade.trimmed().toStdString(), m_storage)) {
        return QVariantMap{
            {"ok", true},
            {"message", studentNo + QStringLiteral(" için ") + courseCode + QStringLiteral(" harf notu (") +
                            letterGrade.trimmed() + QStringLiteral(") kesinleştirildi.")}
        };
    }
    return QVariantMap{{"ok", false}, {"message", QStringLiteral("Harf notu atanamadı.")}};
}

QVariantMap AcademicianMainFrame::recordAttendance(const QString& studentNo,
                                                   const QString& courseCode,
                                                   int hours) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};

    if (hours <= 0)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Lütfen eklenecek saati 0'dan büyük girin.")}};

    int currentAbsent = 0;
    const QString rawAtt = QString::fromStdString(
        m_academician->viewCourseAttendance(courseCode.toStdString(), m_storage));
    if (!rawAtt.contains("yetkiniz yok") && !rawAtt.contains("bulunamadi")) {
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
    if (m_academician->recordOrUpdateAttendance(
            courseCode.toStdString(), studentNo.toStdString(), newTotal, m_storage)) {
        return QVariantMap{
            {"ok", true},
            {"message", studentNo + QStringLiteral(" için devamsızlık güncellendi (Toplam: ") +
                            QString::number(newTotal) + QStringLiteral(" saat).")}
        };
    }
    return QVariantMap{{"ok", false}, {"message", QStringLiteral("Devamsızlık kaydedilemedi.")}};
}

QVariantMap AcademicianMainFrame::changePassword(const QString& oldPass, const QString& newPass) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};

    if (oldPass == newPass) {
        return QVariantMap{
            {"ok", false},
            {"message", QStringLiteral("Yeni şifre mevcut şifreyle aynı olamaz.")}
        };
    }

    if (m_academician->changePassword(oldPass.toStdString(), newPass.toStdString(), m_storage)) {
        m_academician->setPassword(newPass.toStdString());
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

QVariantMap AcademicianMainFrame::addTodo(const QString& task) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};
    const QString trimmed = task.trimmed();
    if (trimmed.isEmpty())
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Lütfen boş olmayan bir görev yazın.")}};
    m_academician->addTodoTask(trimmed.toStdString());
    return QVariantMap{{"ok", true}, {"message", QStringLiteral("Görev eklendi.")}};
}

QVariantMap AcademicianMainFrame::removeTodo(int index) {
    if (!m_academician)
        return QVariantMap{{"ok", false}, {"message", QStringLiteral("Oturum bulunamadı.")}};
    if (m_academician->removeTodoTask(index))
        return QVariantMap{{"ok", true}, {"message", QStringLiteral("Görev silindi.")}};
    return QVariantMap{{"ok", false}, {"message", QStringLiteral("Görev silinemedi.")}};
}

void AcademicianMainFrame::logout() {
    m_academician.reset();
    emit summaryChanged();
    emit logoutRequested();
}
