
import QtQuick
import QtQuick.Controls

Window {
    id: mainWindow

    width: 1200
    height: 750

    minimumWidth: 900
    minimumHeight: 600

    visible: true
    title: "Öğrenci/Akademisyen Bilgi Sistemi"

    color: "#f1f3f6"

    Loader {
        id: pageLoader

        anchors.fill: parent

        source: {
            switch (frameCaller.currentPage) {

                case "home":
                    return "HomeScreen.qml"

                case "studentLogin":
                    return "StudentLogin.qml"

                case "academicianLogin":
                    return "AcademicianLogin.qml"

                case "studentDashboard":
                    return "StudentDashboard.qml"

                case "academicianDashboard":
                    return "AcademicianDashboard.qml"

                default:
                    return "HomeScreen.qml"
            }
        }
    }

    Connections {
        target: pageLoader.item
        ignoreUnknownSignals: true

        function onStudentLoginRequested() {
            frameCaller.showStudentLogin()
        }

        function onAcademicianLoginRequested() {
            frameCaller.showAcademicianLogin()
        }

        function onBackRequested() {
            frameCaller.showHome()
        }

        function onStudentLoginSucceeded() {
            frameCaller.showStudentDashboard()
        }

        function onAcademicianLoginSucceeded() {
            frameCaller.showAcademicianDashboard()
        }

        function onLogoutRequested() {
            frameCaller.showHome()
        }
    }
}
