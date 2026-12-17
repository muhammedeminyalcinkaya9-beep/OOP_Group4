#include "AuthFrame.h"
#include <QRandomGenerator>

AuthFrame::AuthFrame(FrameCaller& frameCaller,
                     DataStorageManager& dtm,
                     StudentMainFrame& studentFrame,
                     AcademicianMainFrame& academicianFrame,
                     QObject* parent)
    : QObject(parent),
      m_frameCaller(frameCaller),
      m_studentFrame(studentFrame),
      m_academicianFrame(academicianFrame),
      m_authLayer(dtm),
      m_captchaCode(QRandomGenerator::global()->bounded(10000, 100000)) {
    connect(&m_studentFrame, &StudentMainFrame::logoutRequested, this, &AuthFrame::logout);
    connect(&m_academicianFrame, &AcademicianMainFrame::logoutRequested, this, &AuthFrame::logout);
}

QString AuthFrame::selectedRole() const { return m_selectedRole; }
QString AuthFrame::currentUserId() const { return m_currentUserId; }
QString AuthFrame::errorMessage() const { return m_errorMessage; }
int AuthFrame::captchaCode() const { return m_captchaCode; }

void AuthFrame::setErrorMessage(const QString& message) {
    if (m_errorMessage == message)
        return;
    m_errorMessage = message;
    emit errorMessageChanged();
}

void AuthFrame::refreshCaptcha() {
    m_captchaCode = QRandomGenerator::global()->bounded(10000, 100000);
    emit captchaCodeChanged();
}

void AuthFrame::selectRole(const QString& role) {
    setErrorMessage("");
    if (m_selectedRole != role) {
        m_selectedRole = role;
        emit selectedRoleChanged();
    }
    refreshCaptcha();

    if (role == "student") {
        m_frameCaller.showStudentLogin();
    } else if (role == "academician") {
        m_frameCaller.showAcademicianLogin();
    }
}

void AuthFrame::onLoginButtonClick(const QString& userId,
                                   const QString& password,
                                   int enteredCaptcha) {
    const QString trimmedId = userId.trimmed();
    if (trimmedId.isEmpty() || password.isEmpty()) {
        setErrorMessage("Please fill in all fields.");
        refreshCaptcha();
        return;
    }

    if (enteredCaptcha != m_captchaCode) {
        setErrorMessage("Invalid verification code.");
        refreshCaptcha();
        return;
    }

    const std::string id = trimmedId.toStdString();
    const std::string pass = password.toStdString();

    if (m_selectedRole == "student") {
        std::unique_ptr<Student> student = m_authLayer.loginStudent(id, pass);
        if (!student) {
            setErrorMessage("Invalid Student ID or password.");
            refreshCaptcha();
            return;
        }
        setErrorMessage("");
        m_currentUserId = trimmedId;
        emit currentUserIdChanged();
        m_studentFrame.openSession(std::move(student));
        m_frameCaller.showStudentDashboard();
    } else if (m_selectedRole == "academician") {
        std::unique_ptr<Academician> academician = m_authLayer.loginAcademician(id, pass);
        if (!academician) {
            setErrorMessage("Invalid Academician ID or password.");
            refreshCaptcha();
            return;
        }
        setErrorMessage("");
        m_currentUserId = trimmedId;
        emit currentUserIdChanged();
        m_academicianFrame.openSession(std::move(academician));
        m_frameCaller.showAcademicianDashboard();
    }
}

void AuthFrame::goBack() {
    setErrorMessage("");
    m_frameCaller.showHome();
}

void AuthFrame::logout() {
    setErrorMessage("");
    m_currentUserId.clear();
    emit currentUserIdChanged();
    refreshCaptcha();
    m_frameCaller.showHome();
}
