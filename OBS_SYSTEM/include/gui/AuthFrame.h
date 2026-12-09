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

    Q_PROPERTY(QString selectedRole READ selectedRole NOTIFY selectedRoleChanged)
    Q_PROPERTY(QString currentUserId READ currentUserId NOTIFY currentUserIdChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)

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

public slots:
    void selectRole(const QString& role);
    void onLoginButtonClick(const QString& userId, const QString& password);
    void goBack();
    void logout();

signals:
    void selectedRoleChanged();
    void currentUserIdChanged();
    void errorMessageChanged();

private:
    FrameCaller& m_frameCaller;
    StudentMainFrame& m_studentFrame;           // giris basariliysa AuthFrame acar
    AcademicianMainFrame& m_academicianFrame;   // giris basariliysa AuthFrame acar
    AuthenticationLayer m_authLayer;

    QString m_selectedRole;
    QString m_currentUserId;
    QString m_errorMessage;

    void setErrorMessage(const QString& message);
};

#endif // AUTHFRAME_H
