#ifndef AUTHFRAME_H
#define AUTHFRAME_H

#include <QObject>
#include <QString>
#include "FrameCaller.h"
#include "AuthenticationLayer.h"
#include "DataStorageManager.h"
#include "StudentMainFrame.h"
#include "AcademicianMainFrame.h"

class AuthFrame : public QObject {
    Q_OBJECT

public:
    explicit AuthFrame(FrameCaller& frameCaller,
                       DataStorageManager& dtm,
                       StudentMainFrame& studentFrame,
                       AcademicianMainFrame& academicianFrame,
                       QObject* parent = nullptr);
    ~AuthFrame() override = default;

    QString selectedRole() const;
    QString currentUserId() const;
    QString errorMessage() const;
    int captchaCode() const;

public slots:
    void selectRole(const QString& role);
    void refreshCaptcha();
    void onLoginButtonClick(const QString& userId, const QString& password, int enteredCaptcha);
    void goBack();
    void logout();

signals:
    void selectedRoleChanged();
    void currentUserIdChanged();
    void errorMessageChanged();
    void captchaCodeChanged();

private:
    FrameCaller& m_frameCaller;
    StudentMainFrame& m_studentFrame;
    AcademicianMainFrame& m_academicianFrame;
    AuthenticationLayer m_authLayer;

    QString m_selectedRole;
    QString m_currentUserId;
    QString m_errorMessage;
    int m_captchaCode;

    void setErrorMessage(const QString& message);
};

#endif // AUTHFRAME_H
