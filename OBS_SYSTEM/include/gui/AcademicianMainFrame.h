#ifndef ACADEMICIANMAINFRAME_H
#define ACADEMICIANMAINFRAME_H

#include <QObject>
#include <QString>
#include <memory>
#include "Academician.h"

class AcademicianMainFrame : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString activeMenu READ activeMenu NOTIFY activeMenuChanged)
    Q_PROPERTY(QString contentText READ contentText NOTIFY contentTextChanged)

public:
    explicit AcademicianMainFrame(QObject* parent = nullptr);
    ~AcademicianMainFrame() override = default;

    QString activeMenu() const;
    QString contentText() const;

    // AuthFrame giris basarili olunca giris yapan Academician nesnesini buraya verir
    void openSession(std::unique_ptr<Academician> academician);

public slots:
    void onMenuSelected(const QString& menuName);
    void onLogoutClicked();

signals:
    void activeMenuChanged();
    void contentTextChanged();
    void logoutRequested(); // AuthFrame dinler, ana menuye doner

private:
    std::unique_ptr<Academician> m_academician; // Frame -> Academician -> AcademicianLayer

    QString m_activeMenu;
    QString m_contentText;

    void setContentText(const QString& text);
};

#endif // ACADEMICIANMAINFRAME_H
