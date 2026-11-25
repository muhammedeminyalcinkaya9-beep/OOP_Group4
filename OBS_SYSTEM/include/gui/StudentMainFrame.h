#ifndef STUDENTMAINFRAME_H
#define STUDENTMAINFRAME_H

#include <QObject>
#include <QString>
#include "AuthFrame.h"
#include "StudentLayer.h"

class StudentMainFrame : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString activeMenu READ activeMenu NOTIFY activeMenuChanged)
    Q_PROPERTY(QString contentText READ contentText NOTIFY contentTextChanged)

public:
    explicit StudentMainFrame(AuthFrame& authFrame, QObject* parent = nullptr);
    ~StudentMainFrame() override = default;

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
    StudentLayer m_studentLayer;

    QString m_activeMenu;
    QString m_contentText;

    void setContentText(const QString& text);
};

#endif // STUDENTMAINFRAME_H
