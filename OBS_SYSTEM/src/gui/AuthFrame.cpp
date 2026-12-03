#include "AuthFrame.h"

AuthFrame::AuthFrame(FrameCaller& frameCaller, QObject* parent)
    : QObject(parent),
      m_frameCaller(frameCaller) {}

QString AuthFrame::selectedRole() const { return m_selectedRole; }
QString AuthFrame::currentUserId() const { return m_currentUserId; }
QString AuthFrame::errorMessage() const { return m_errorMessage; }

void AuthFrame::setErrorMessage(const QString& message) {
    if (m_errorMessage == message)
        return;
    m_errorMessage = message;
    emit errorMessageChanged();
}

void AuthFrame::selectRole(const QString& role) {
    setErrorMessage("");
    if (m_selectedRole != role) {
        m_selectedRole = role;
        emit selectedRoleChanged();
    }

    if (role == "student") {
        m_frameCaller.showStudentLogin();
    } else if (role == "academician") {
        m_frameCaller.showAcademicianLogin();
    }
}

void AuthFrame::onLoginButtonClick(const QString& userId, const QString& password) {
    const QString trimmedId = userId.trimmed();
    if (trimmedId.isEmpty() || password.isEmpty()) {
        setErrorMessage("Lütfen tüm alanları doldurun.");
        return;
    }

    // TODO: m_authLayer.login(trimmedId.toStdString(), password.toStdString(), ...) ile doğrulama eklenecek
    setErrorMessage("");
    m_currentUserId = trimmedId;
    emit currentUserIdChanged();

    if (m_selectedRole == "student") {
        m_frameCaller.showStudentDashboard();
    } else if (m_selectedRole == "academician") {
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
    m_frameCaller.showHome();
}
