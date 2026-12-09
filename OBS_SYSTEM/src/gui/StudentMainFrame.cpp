#include "StudentMainFrame.h"

StudentMainFrame::StudentMainFrame(QObject* parent)
    : QObject(parent),
      m_activeMenu("Genel Bakış"),
      m_contentText("Duyurular ve öğrenci bilgileri burada gösterilecek.") {}

QString StudentMainFrame::activeMenu() const { return m_activeMenu; }
QString StudentMainFrame::contentText() const { return m_contentText; }

void StudentMainFrame::openSession(std::unique_ptr<Student> student) {
    m_student = std::move(student);
}

void StudentMainFrame::setContentText(const QString& text) {
    if (m_contentText == text)
        return;
    m_contentText = text;
    emit contentTextChanged();
}

void StudentMainFrame::onMenuSelected(const QString& menuName) {
    if (m_activeMenu != menuName) {
        m_activeMenu = menuName;
        emit activeMenuChanged();
    }

    // TODO: Menüye göre m_student->studentLayer üzerinden ilgili servis çağrılacak
    if (menuName == "Genel Bakış") {
        setContentText("Duyurular ve öğrenci bilgileri burada gösterilecek.");
    } else if (menuName == "Ders Programım") {
        setContentText("Ders programı verileri (ScheduleService_Student) burada gösterilecek.");
    } else if (menuName == "Notlarım") {
        setContentText("Not bilgileri (GradeInformationService_Student) burada gösterilecek.");
    } else if (menuName == "Devamsızlık Bilgilerim") {
        setContentText("Devamsızlık kayıtları (AttendanceService_Student) burada gösterilecek.");
    } else if (menuName == "Ders Kayıt İşlemleri") {
        setContentText("Ders kayıt ekranı (CourseRegistrationService_Student) burada gösterilecek.");
    } else if (menuName == "Transkript") {
        setContentText("Transkript bilgileri (TranscriptService_Student) burada gösterilecek.");
    } else if (menuName == "Kişisel Bilgilerim") {
        setContentText("Öğrenci genel bilgileri (GeneralInformationService_Student) burada gösterilecek.");
    } else if (menuName == "Duyurular") {
        setContentText("Akademik takvim ve duyurular (AcademicCalendarService_Student) burada gösterilecek.");
    } else {
        setContentText(menuName + " içeriği yakında eklenecek.");
    }
}

void StudentMainFrame::onLogoutClicked() {
    m_activeMenu = "Genel Bakış";
    emit activeMenuChanged();
    setContentText("Duyurular ve öğrenci bilgileri burada gösterilecek.");
    m_student.reset();
    emit logoutRequested();
}
