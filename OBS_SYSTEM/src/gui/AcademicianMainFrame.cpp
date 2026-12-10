#include "AcademicianMainFrame.h"

AcademicianMainFrame::AcademicianMainFrame(QObject* parent)
    : QObject(parent),
      m_activeMenu("Genel Bakış"),
      m_contentText("Dersler ve akademik işlemler burada gösterilecek.") {}

QString AcademicianMainFrame::activeMenu() const { return m_activeMenu; }
QString AcademicianMainFrame::contentText() const { return m_contentText; }

void AcademicianMainFrame::openSession(std::unique_ptr<Academician> academician) {
    m_academician = std::move(academician);
}

void AcademicianMainFrame::setContentText(const QString& text) {
    if (m_contentText == text)
        return;
    m_contentText = text;
    emit contentTextChanged();
}

void AcademicianMainFrame::onMenuSelected(const QString& menuName) {
    if (m_activeMenu != menuName) {
        m_activeMenu = menuName;
        emit activeMenuChanged();
    }

    // TODO: Menüye göre m_academician->academicianLayer üzerinden ilgili servis çağrılacak
    if (menuName == "Genel Bakış") {
        setContentText("Dersler ve akademik işlemler burada gösterilecek.");
    } else if (menuName == "Derslerim") {
        setContentText("Verilen dersler listesi burada gösterilecek.");
    } else if (menuName == "Sınıf Listeleri") {
        setContentText("Danışman / sınıf listeleri (AdviseeAndClassListService_Academician) burada gösterilecek.");
    } else if (menuName == "Not Girişi") {
        setContentText("Not girişi ekranı (GradeService_Academician) burada gösterilecek.");
    } else if (menuName == "Devamsızlık İşlemleri") {
        setContentText("Yoklama / devamsızlık girişi (AttendanceService_Academician) burada gösterilecek.");
    } else if (menuName == "Ders Programım") {
        setContentText("Akademisyen ders programı (ScheduleService_Academician) burada gösterilecek.");
    } else if (menuName == "Duyurular") {
        setContentText("Akademik takvim ve duyurular (AcademicCalendarService_Academician) burada gösterilecek.");
    } else if (menuName == "Profilim") {
        setContentText("Akademisyen profil bilgileri (GeneralInformationService_Academician) burada gösterilecek.");
    } else {
        setContentText(menuName + " içeriği yakında eklenecek.");
    }
}

void AcademicianMainFrame::onLogoutClicked() {
    m_activeMenu = "Genel Bakış";
    emit activeMenuChanged();
    setContentText("Dersler ve akademik işlemler burada gösterilecek.");
    m_academician.reset();
    emit logoutRequested();
}
