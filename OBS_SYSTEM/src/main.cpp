#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

#include "FrameCaller.h"
#include "AuthFrame.h"
#include "StudentMainFrame.h"
#include "AcademicianMainFrame.h"

int main(int argc, char *argv[])
{
    QQuickStyle::setStyle("Basic");

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    FrameCaller frameCaller;
    AuthFrame authFrame(frameCaller);
    StudentMainFrame studentFrame(authFrame);
    AcademicianMainFrame academicianFrame(authFrame);

    engine.rootContext()->setContextProperty("frameCaller", &frameCaller);
    engine.rootContext()->setContextProperty("authFrame", &authFrame);
    engine.rootContext()->setContextProperty("studentFrame", &studentFrame);
    engine.rootContext()->setContextProperty("academicianFrame", &academicianFrame);

    engine.loadFromModule("OOP_Group4", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
