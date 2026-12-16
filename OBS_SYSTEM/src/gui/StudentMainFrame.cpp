#include "StudentMainFrame.h"

namespace {
QString extractPrefixedValue(const QString& text, const QString& prefix, const QString& fallback) {
    const QStringList lines = text.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : lines) {
        if (line.startsWith(prefix))
            return line.mid(prefix.size()).trimmed();
    }
    return fallback;
}
} // namespace

StudentMainFrame::StudentMainFrame(DataStorageManager& storage,
                                   SimulationDate& simulationDate,
                                   QObject* parent)
    : QObject(parent),
      m_storage(storage),
      m_simulationDate(simulationDate),
      m_activeMenu("Genel Bakış"),
      m_contentText("Öğrenci bilgileri yükleniyor..."),
      m_agnoText("0.00"),
      m_totalCreditsText("0"),
      m_activeCoursesText("0"),
      m_totalAbsencesText("0"),
      m_selectedGradeCourse("Tümü"),
      m_actionFeedbackIsError(false) {
    connect(&m_simulationDate,
            &SimulationDate::currentDateChanged,
            this,
            &StudentMainFrame::onSimulationDateChanged);
}

QString StudentMainFrame::activeMenu() const { return m_activeMenu; }
QString StudentMainFrame::contentText() const { return m_contentText; }
QString StudentMainFrame::studentDisplayName() const { return m_studentDisplayName; }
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
        return QStringLiteral("Ders kayıt dönemi AKTİF (") + period + QStringLiteral("). Ders ekleyip danışman onayına gönderebilirsiniz.");
    return QStringLiteral("Ders kayıt dönemi KAPALI. Aktif kayıt tarihleri: ") + period +
           QStringLiteral(" (Sol alttan Simülasyon Tarihini değiştirerek test edebilirsiniz).");
}

QStringList StudentMainFrame::availableCourses() const { return m_availableCourses; }
QStringList StudentMainFrame::selectedCourses() const { return m_selectedCourses; }
QStringList StudentMainFrame::pendingCourses() const { return m_pendingCourses; }
QStringList StudentMainFrame::activeCourseCodes() const { return m_activeCourseCodes; }
QString StudentMainFrame::selectedGradeCourse() const { return m_selectedGradeCourse; }
QStringList StudentMainFrame::todoItems() const { return m_todoItems; }
QString StudentMainFrame::actionFeedback() const { return m_actionFeedback; }
bool StudentMainFrame::actionFeedbackIsError() const { return m_actionFeedbackIsError; }

void StudentMainFrame::setContentText(const QString& text) {
    if (m_contentText == text)
        return;
    m_contentText = text;
    emit contentTextChanged();
}

void StudentMainFrame::setActionFeedback(const QString& message, bool isError) {
    if (m_actionFeedback == message && m_actionFeedbackIsError == isError)
        return;
    m_actionFeedback = message;
    m_actionFeedbackIsError = isError;
    emit actionFeedbackChanged();
}

void StudentMainFrame::openSession(std::unique_ptr<Student> student) {
    m_student = std::move(student);
    m_selectedCourses.clear();
    m_availableCourses.clear();
    m_pendingCourses.clear();
    m_activeCourseCodes.clear();
    m_selectedGradeCourse = "Tümü";
    m_todoItems.clear();
    emit registrationDataChanged();
    emit gradesFilterChanged();
    emit todoItemsChanged();
    setActionFeedback("", false);

    if (m_activeMenu != "Genel Bakış") {
        m_activeMenu = "Genel Bakış";
        emit activeMenuChanged();
    }

    refreshSummaryStats();
    refreshRegistrationState();
    refreshCurrentMenuContent();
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
    const QStringList attendanceLines = attendance.split('\n', Qt::SkipEmptyParts);
    for (const QString& line : attendanceLines) {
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

void StudentMainFrame::refreshRegistrationState() {
    emit registrationStateChanged();
}

void StudentMainFrame::refreshCourseRegistrationData() {
    m_availableCourses.clear();
    m_selectedCourses.clear();
    m_pendingCourses.clear();

    if (m_student) {
        const QString rawAvailable = QString::fromStdString(m_student->viewAvailableCourses(m_storage));
        if (rawAvailable != "Alinabilecek ders bulunamadi.")
            m_availableCourses = rawAvailable.split('\n', Qt::SkipEmptyParts);

        const QString rawPending = QString::fromStdString(m_student->viewPendingCourses(m_storage));
        if (rawPending != "Onay bekleyen ders bulunamadi.")
            m_pendingCourses = rawPending.split('\n', Qt::SkipEmptyParts);
    }

    emit registrationDataChanged();
}

void StudentMainFrame::refreshTodoItems() {
    m_todoItems.clear();
    if (m_student) {
        const QString raw = QString::fromStdString(m_student->viewTodoList());
        if (raw != "Yapilacak gorev yok.") {
            const QStringList lines = raw.split('\n', Qt::SkipEmptyParts);
            for (const QString& line : lines) {
                const int dotIndex = line.indexOf(". ");
                m_todoItems.append(dotIndex >= 0 ? line.mid(dotIndex + 2) : line);
            }
        }
    }
    emit todoItemsChanged();
}

void StudentMainFrame::refreshCurrentMenuContent() {
    if (!m_student) {
        setContentText("Oturum bulunamadı.");
        return;
    }

    if (m_activeMenu == "Genel Bakış") {
        const QString generalInfo = QString::fromStdString(
            m_student->viewGeneralInfo(m_storage, m_simulationDate.currentDate().year()));
        const QString advisorInfo = QString::fromStdString(m_student->viewAdvisorInfo(m_storage));
        const QString overview =
            generalInfo +
            "\n\n--- Danışman Bilgisi ---\n" + advisorInfo +
            "\n\n--- Akademik Dönem Durumu ---\n" +
            "Simülasyon Tarihi: " + m_simulationDate.currentDate().toString("dd.MM.yyyy") +
            "\nDurum: " + m_simulationDate.activePeriodStatus() +
            "\nDers Kayıt Tarihleri: " + m_simulationDate.registrationPeriodText();
        setContentText(overview);
    } else if (m_activeMenu == "Ders Programım") {
        setContentText(QString::fromStdString(m_student->viewCourseSchedule(m_storage)));
    } else if (m_activeMenu == "Sınav Takvimi") {
        setContentText(QString::fromStdString(m_student->viewExamSchedule(m_storage)));
    } else if (m_activeMenu == "Notlarım") {
        m_activeCourseCodes.clear();
        m_activeCourseCodes.append("Tümü");
        for (const std::string& code : m_student->getActiveCourseCodes(m_storage))
            m_activeCourseCodes.append(QString::fromStdString(code));
        m_selectedGradeCourse = "Tümü";
        emit gradesFilterChanged();
        setContentText(QString::fromStdString(m_student->viewGrades(m_storage)));
    } else if (m_activeMenu == "Devamsızlık Bilgilerim") {
        setContentText(QString::fromStdString(m_student->viewAttendance(m_storage)));
    } else if (m_activeMenu == "Ders Kayıt İşlemleri") {
        refreshCourseRegistrationData();
        refreshRegistrationState();
        setContentText(registrationStatusText());
    } else if (m_activeMenu == "Dönem Ortalamaları") {
        setContentText(QString::fromStdString(m_student->viewSemesterGpas(m_storage)));
    } else if (m_activeMenu == "Transkript") {
        setContentText(QString::fromStdString(m_student->viewTranscript(m_storage)));
    } else if (m_activeMenu == "Danışman Bilgisi") {
        setContentText(QString::fromStdString(m_student->viewAdvisorInfo(m_storage)));
    } else if (m_activeMenu == "Kişisel Bilgilerim") {
        setContentText(QString::fromStdString(
            m_student->viewGeneralInfo(m_storage, m_simulationDate.currentDate().year())));
    } else if (m_activeMenu == "Akademik Takvim" || m_activeMenu == "Duyurular") {
        setContentText(QString::fromStdString(m_student->viewAcademicCalendar(m_storage)));
    } else if (m_activeMenu == "Şifre Değiştir") {
        setContentText("Şifre değiştirme formu aktif.");
    } else if (m_activeMenu == "Yapılacaklar Listesi") {
        refreshTodoItems();
        setContentText(QString::fromStdString(m_student->viewTodoList()));
    } else {
        setContentText(m_activeMenu + " içeriği yakında eklenecek.");
    }
}

void StudentMainFrame::onMenuSelected(const QString& menuName) {
    setActionFeedback("", false);

    if (m_activeMenu != menuName) {
        m_activeMenu = menuName;
        emit activeMenuChanged();
    }

    refreshCurrentMenuContent();
}

void StudentMainFrame::selectGradeCourse(const QString& courseCode) {
    if (!m_student)
        return;

    m_selectedGradeCourse = courseCode;
    emit gradesFilterChanged();

    if (courseCode == "Tümü" || courseCode.isEmpty())
        setContentText(QString::fromStdString(m_student->viewGrades(m_storage)));
    else
        setContentText(QString::fromStdString(
            m_student->viewGradesByCourse(courseCode.toStdString(), m_storage)));
}

void StudentMainFrame::addCourse(const QString& courseItem) {
    if (!m_student)
        return;

    if (!m_simulationDate.isCourseRegistrationOpen()) {
        setActionFeedback("Ders kayıt dönemi kapalı olduğu için ders eklenemez.", true);
        return;
    }

    const int sepIndex = courseItem.indexOf(" - ");
    const QString courseCode = (sepIndex > 0 ? courseItem.left(sepIndex) : courseItem).trimmed();
    if (courseCode.isEmpty())
        return;

    if (m_student->addCourseToSelection(courseCode.toStdString())) {
        m_selectedCourses.append(courseCode);
        emit registrationDataChanged();
        setActionFeedback(courseCode + " seçilen derslere eklendi.", false);
    } else {
        setActionFeedback(courseCode + " zaten seçili veya eklenemiyor.", true);
    }
}

void StudentMainFrame::removeCourse(const QString& courseCode) {
    if (!m_student)
        return;

    if (!m_simulationDate.isCourseRegistrationOpen()) {
        setActionFeedback("Ders kayıt dönemi kapalı olduğu için işlem yapılamaz.", true);
        return;
    }

    if (m_student->removeCourseFromSelection(courseCode.toStdString())) {
        m_selectedCourses.removeAll(courseCode);
        emit registrationDataChanged();
        setActionFeedback(courseCode + " seçimden çıkarıldı.", false);
    } else {
        setActionFeedback(courseCode + " seçim listesinde bulunamadı.", true);
    }
}

void StudentMainFrame::submitCourseRegistration() {
    if (!m_student)
        return;

    if (!m_simulationDate.isCourseRegistrationOpen()) {
        setActionFeedback("Ders kayıt dönemi kapalı olduğu için onay gönderilemez.", true);
        return;
    }

    if (m_selectedCourses.isEmpty()) {
        setActionFeedback("Lütfen önce en az bir ders seçin.", true);
        return;
    }

    if (m_student->submitCourseRegistration(m_storage)) {
        refreshCourseRegistrationData();
        refreshSummaryStats();
        setActionFeedback("Ders kaydınız danışman onayına (PENDING) gönderildi!", false);
    } else {
        setActionFeedback("Ders kaydı gönderilemedi (ön koşul, kontenjan veya mevcut kayıt hatası).", true);
    }
}

void StudentMainFrame::changePassword(const QString& oldPass,
                                      const QString& newPass,
                                      const QString& confirmPass) {
    if (!m_student)
        return;

    if (oldPass.isEmpty() || newPass.isEmpty() || confirmPass.isEmpty()) {
        setActionFeedback("Lütfen tüm şifre alanlarını doldurun.", true);
        return;
    }

    if (newPass != confirmPass) {
        setActionFeedback("Yeni şifre ile tekrarı eşleşmiyor.", true);
        return;
    }

    if (oldPass == newPass) {
        setActionFeedback("Yeni şifre mevcut şifreyle aynı olamaz.", true);
        return;
    }

    if (m_student->changePassword(oldPass.toStdString(), newPass.toStdString(), m_storage)) {
        setActionFeedback("Şifreniz başarıyla güncellendi ve kaydedildi.", false);
    } else {
        setActionFeedback("Mevcut şifre hatalı veya güncelleme kaydedilemedi.", true);
    }
}

void StudentMainFrame::addTodoTask(const QString& task) {
    if (!m_student)
        return;

    const QString trimmed = task.trimmed();
    if (trimmed.isEmpty()) {
        setActionFeedback("Lütfen boş olmayan bir görev yazın.", true);
        return;
    }

    m_student->addTodoTask(trimmed.toStdString());
    refreshTodoItems();
    setActionFeedback("Görev listeye eklendi.", false);
}

void StudentMainFrame::removeTodoTask(int index) {
    if (!m_student)
        return;

    if (m_student->removeTodoTask(index)) {
        refreshTodoItems();
        setActionFeedback("Görev listeden silindi.", false);
    } else {
        setActionFeedback("Görev silinemedi.", true);
    }
}

void StudentMainFrame::onSimulationDateChanged() {
    refreshRegistrationState();
    if (!m_student)
        return;

    refreshSummaryStats();
    if (m_activeMenu == "Genel Bakış" ||
        m_activeMenu == "Ders Kayıt İşlemleri" ||
        m_activeMenu == "Kişisel Bilgilerim")
        refreshCurrentMenuContent();
}

void StudentMainFrame::onLogoutClicked() {
    m_activeMenu = "Genel Bakış";
    emit activeMenuChanged();
    setContentText("Öğrenci bilgileri yükleniyor...");
    m_student.reset();
    m_selectedCourses.clear();
    m_availableCourses.clear();
    m_pendingCourses.clear();
    m_activeCourseCodes.clear();
    m_selectedGradeCourse = "Tümü";
    m_todoItems.clear();
    emit registrationDataChanged();
    emit gradesFilterChanged();
    emit todoItemsChanged();
    setActionFeedback("", false);
    refreshSummaryStats();
    emit logoutRequested();
}
