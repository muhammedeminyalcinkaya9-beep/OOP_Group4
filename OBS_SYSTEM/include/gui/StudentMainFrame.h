#ifndef STUDENTMAINFRAME_H
#define STUDENTMAINFRAME_H

#include <QObject>
#include <QString>
#include <memory>
#include "Student.h"

class StudentMainFrame : public QObject {
    Q_OBJECT

    Q_PROPERTY(QString activeMenu READ activeMenu NOTIFY activeMenuChanged)
    Q_PROPERTY(QString contentText READ contentText NOTIFY contentTextChanged)

public:
    explicit StudentMainFrame(QObject* parent = nullptr);
    ~StudentMainFrame() override = default;

    QString activeMenu() const;
    QString contentText() const;

    // AuthFrame giris basarili olunca giris yapan Student nesnesini buraya verir
    void openSession(std::unique_ptr<Student> student);

public slots:
    void onMenuSelected(const QString& menuName);
    void onLogoutClicked();

signals:
    void activeMenuChanged();
    void contentTextChanged();
    void logoutRequested(); // AuthFrame dinler, ana menuye doner

private:
    std::unique_ptr<Student> m_student; // Frame -> Student -> StudentLayer

    QString m_activeMenu;
    QString m_contentText;

    void setContentText(const QString& text);
};

#endif // STUDENTMAINFRAME_H
