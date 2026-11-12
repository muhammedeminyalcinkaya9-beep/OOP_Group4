
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>

#include "FrameCaller.h"

int main(int argc, char *argv[])
{
    QQuickStyle::setStyle("Basic");

    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    FrameCaller frameCaller;

    engine.rootContext()->setContextProperty(
        "frameCaller",
        &frameCaller
    );

    engine.loadFromModule("OOP_Group4", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
