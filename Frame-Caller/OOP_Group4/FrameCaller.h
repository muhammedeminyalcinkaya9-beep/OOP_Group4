
#ifndef FRAMECALLER_H
#define FRAMECALLER_H

#include <QObject>
#include <QString>

class FrameCaller : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        QString currentPage
        READ currentPage
        NOTIFY currentPageChanged
    )

public:
    explicit FrameCaller(QObject *parent = nullptr);

    QString currentPage() const;

public slots:
    void showHome();

    void showStudentLogin();
    void showAcademicianLogin();

    void showStudentDashboard();
    void showAcademicianDashboard();

    signals:
        void currentPageChanged();

private:
    QString m_currentPage;

    void changePage(const QString &page);
};

#endif
