
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: homeScreen

    signal studentLoginRequested()
    signal academicianLoginRequested()

    Rectangle {
        anchors.fill: parent
        color: "#f1f3f6"
    }

    ColumnLayout {
        anchors.centerIn: parent
        width: 440
        spacing: 22

        Text {
            text: "***"
            color: "#263b60"
            font.pixelSize: 34
            font.bold: true
            Layout.alignment: Qt.AlignHCenter
        }

        Text {
            text: "Öğrenci Bilgi Sistemi"
            color: "#68758a"
            font.pixelSize: 17
            Layout.alignment: Qt.AlignHCenter
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 300

            radius: 16
            color: "white"

            border.color: "#e1e6ed"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 30
                spacing: 20

                Text {
                    text: "Giriş Türünü Seçin"
                    color: "#263b60"
                    font.pixelSize: 22
                    font.bold: true

                    Layout.alignment: Qt.AlignHCenter
                }

                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 58

                    text: "ÖĞRENCİ GİRİŞİ"

                    onClicked: {
                        homeScreen.studentLoginRequested()
                    }

                    background: Rectangle {
                        radius: 8
                        color: "#263b60"
                    }

                    contentItem: Text {
                        text: parent.text
                        color: "white"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 58

                    text: "AKADEMİSYEN GİRİŞİ"

                    onClicked: {
                        homeScreen.academicianLoginRequested()
                    }

                    background: Rectangle {
                        radius: 8
                        color: "#3974b9"
                    }

                    contentItem: Text {
                        text: parent.text
                        color: "white"
                        font.bold: true
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                }
            }
        }

        
    }
}
