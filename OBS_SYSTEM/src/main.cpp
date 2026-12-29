#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include "AcademicianMainFrame.h"
#include "AuthFrame.h"
#include "DataStorageManager.h"
#include "FrameCaller.h"
#include "MainWindow.h"
#include "SimulationDate.h"
#include "StudentMainFrame.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");

    if (QFile::exists(QCoreApplication::applicationDirPath() + "/data/users.txt")) {
        QDir::setCurrent(QCoreApplication::applicationDirPath());
    }

    FrameCaller frameCaller;
    SimulationDate simulationDate;
    DataStorageManager dataStorageManager;
    StudentMainFrame studentFrame(dataStorageManager, simulationDate);
    AcademicianMainFrame academicianFrame(dataStorageManager, simulationDate);
    AuthFrame authFrame(frameCaller, dataStorageManager, studentFrame, academicianFrame);

    MainWindow mainWindow(frameCaller, authFrame, studentFrame, academicianFrame, simulationDate);
    mainWindow.show();

    return app.exec();
}
