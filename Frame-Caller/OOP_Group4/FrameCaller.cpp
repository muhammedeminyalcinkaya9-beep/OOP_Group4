
#include "FrameCaller.h"

FrameCaller::FrameCaller(QObject *parent)
    : QObject(parent),
      m_currentPage("home")
{
}

QString FrameCaller::currentPage() const
{
    return m_currentPage;
}

void FrameCaller::changePage(const QString &page)
{
    if (m_currentPage == page)
        return;

    m_currentPage = page;

    emit currentPageChanged();
}

void FrameCaller::showHome()
{
    changePage("home");
}

void FrameCaller::showStudentLogin()
{
    changePage("studentLogin");
}

void FrameCaller::showAcademicianLogin()
{
    changePage("academicianLogin");
}

void FrameCaller::showStudentDashboard()
{
    changePage("studentDashboard");
}

void FrameCaller::showAcademicianDashboard()
{
    changePage("academicianDashboard");
}
