#ifndef ACADEMICIANMAINFRAME_H
#define ACADEMICIANMAINFRAME_H

#include <QObject>
#include <QString>
#include "AuthFrame.h"
#include "AcademicianLayer.h"

class AcademicianMainFrame : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString activeMenu READ activeMenu NOTIFY activeMenuChanged)
    Q_PROPERTY(QString contentText READ contentText NOTIFY contentTextChanged)

public:
    explicit AcademicianMainFrame(AuthFrame& authFrame, QObject* parent = nullptr);
    ~AcademicianMainFrame() override = default;

    QString activeMenu() const;
    QString contentText() const;

public slots:
    void onMenuSelected(const QString& menuName);
    void onLogoutClicked();

signals:
    void activeMenuChanged();
    void contentTextChanged();

private:
    AuthFrame& m_authFrame;
    AcademicianLayer m_academicianLayer;

    QString m_activeMenu;
    QString m_contentText;

    void setContentText(const QString& text);
};

#endif // ACADEMICIANMAINFRAME_H
