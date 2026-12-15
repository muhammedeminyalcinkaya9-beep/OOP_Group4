#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include "SimulationDate.h"
#include "FrameCaller.h"
#include "DataStorageManager.h"
#include "AuthFrame.h"
#include "StudentMainFrame.h"
#include "AcademicianMainFrame.h"

int main(int argc, char *argv[])
{
    QQuickStyle::setStyle("Basic");

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    FrameCaller frameCaller;
    SimulationDate simulationDate;
    DataStorageManager dataStorageManager;
    StudentMainFrame studentFrame(dataStorageManager, simulationDate);
    AcademicianMainFrame academicianFrame;
    AuthFrame authFrame(frameCaller, dataStorageManager, studentFrame, academicianFrame);

    engine.rootContext()->setContextProperty("frameCaller", &frameCaller);
    engine.rootContext()->setContextProperty("authFrame", &authFrame);
    engine.rootContext()->setContextProperty("studentFrame", &studentFrame);
    engine.rootContext()->setContextProperty("academicianFrame", &academicianFrame);
    engine.rootContext()->setContextProperty(
        "simulationDate", &simulationDate);

    engine.loadFromModule("OOP_Group4", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
