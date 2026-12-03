import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: academicianLogin

    Rectangle {
        anchors.fill: parent
        color: "#f1f3f6"
    }

    Rectangle {
        width: 420
        height: 390

        anchors.centerIn: parent

        radius: 16
        color: "white"
        border.color: "#e1e6ed"

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 30
            spacing: 17

            Text {
                text: "AKADEMİSYEN GİRİŞİ"
                color: "#263b60"
                font.pixelSize: 23
                font.bold: true

                Layout.alignment: Qt.AlignHCenter
            }

            TextField {
                id: usernameField

                Layout.fillWidth: true
                placeholderText: "Akademisyen kullanıcı adı"
            }

            TextField {
                id: passwordField

                Layout.fillWidth: true
                placeholderText: "Şifre"
                echoMode: TextInput.Password
            }

            Text {
                id: errorText

                text: authFrame.errorMessage
                color: "#d33b3b"
                font.pixelSize: 13
            }

            Button {
                Layout.fillWidth: true
                Layout.preferredHeight: 50

                text: "GİRİŞ YAP"

                onClicked: {
                    authFrame.onLoginButtonClick(usernameField.text, passwordField.text)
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

            Button {
                Layout.fillWidth: true

                text: "GERİ DÖN"

                onClicked: {
                    authFrame.goBack()
                }
            }
        }
    }
}
