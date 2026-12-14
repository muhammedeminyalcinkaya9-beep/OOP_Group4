import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: academicianDashboard
    Dialog {
        id: dateDialog

        title: "Simülasyon Tarihini Değiştir"
        anchors.centerIn: parent
        modal: true
        width: 340

        standardButtons: Dialog.Ok | Dialog.Cancel

        onOpened: {
            dateInput.text = Qt.formatDate(
                simulationDate.currentDate,
                "dd.MM.yyyy"
            )
            errorText.visible = false
        }

        ColumnLayout {
            anchors.fill: parent
            spacing: 12

            Label {
                text: "Yeni tarih (GG.AA.YYYY)"
            }

            TextField {
                id: dateInput
                Layout.fillWidth: true
                inputMask: "99.99.9999"
            }

            Label {
                id: errorText
                text: "Geçersiz tarih!"
                color: "red"
                visible: false
            }

            Button {
                Layout.fillWidth: true
                text: "Bugünün Tarihine Dön"

                onClicked: {
                    simulationDate.resetDate()
                    dateDialog.close()
                }
            }
        }

        onAccepted: {
            var parts = dateInput.text.split(".")
            var day = Number(parts[0])
            var month = Number(parts[1])
            var year = Number(parts[2])

            var newDate = new Date(year, month - 1, day)

            if (year < 1000 ||
                newDate.getFullYear() !== year ||
                newDate.getMonth() !== month - 1 ||
                newDate.getDate() !== day) {

                dateDialog.open()
                errorText.visible = true
                return
            }

            simulationDate.currentDate = newDate
        }
    }

    Rectangle {
        anchors.fill: parent
        color: "#f1f3f6"
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            Layout.preferredWidth: 240
            Layout.fillHeight: true
            color: "#263b60"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 18

                Text {
                    text: "OBS SYSTEM"
                    color: "white"
                    font.pixelSize: 23
                    font.bold: true
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 1
                    color: "#526581"
                }

                Repeater {
                    model: [
                        "Genel Bakış",
                        "Derslerim",
                        "Sınıf Listeleri",
                        "Not Girişi",
                        "Devamsızlık İşlemleri",
                        "Ders Programım",
                        "Duyurular",
                        "Profilim"
                    ]

                    delegate: Button {
                        Layout.fillWidth: true
                        text: modelData

                        onClicked: {
                            academicianFrame.onMenuSelected(modelData)
                        }

                        background: Rectangle {
                            radius: 6
                            color: academicianFrame.activeMenu === modelData ? "#3974b9" : "transparent"
                        }

                        contentItem: Text {
                            text: parent.text
                            color: "white"
                            font.pixelSize: 14
                            verticalAlignment: Text.AlignVCenter
                            elide: Text.ElideRight
                        }
                    }
                }

                Item {
                    Layout.fillHeight: true
                }
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 110
                    radius: 8
                    color: "#304a73"

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 4

                        Text {
                            Layout.alignment: Qt.AlignHCenter
                            text: "Simülasyon Tarihi"
                            color: "#cbd5e1"
                            font.pixelSize: 12
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 4

                            Button {
                                Layout.preferredWidth: 30
                                Layout.preferredHeight: 30
                                text: "❮"

                                onClicked: simulationDate.previousImportantDate()

                                background: Rectangle {
                                    color: "#3974b9"
                                    radius: 6
                                }

                                contentItem: Text {
                                    text: parent.text
                                    color: "white"
                                    horizontalAlignment: Text.AlignHCenter
                                    verticalAlignment: Text.AlignVCenter
                                }
                            }

                            Text {
                                Layout.fillWidth: true
                                horizontalAlignment: Text.AlignHCenter

                                text: Qt.formatDate(
                                    simulationDate.currentDate,
                                    "dd.MM.yyyy"
                                )

                                color: "white"
                                font.pixelSize: 18
                                font.bold: true
                            }

                            Button {
                                Layout.preferredWidth: 30
                                Layout.preferredHeight: 30
                                text: "❯"

                                onClicked: simulationDate.nextImportantDate()

                                background: Rectangle {
                                    color: "#3974b9"
                                    radius: 6
                                }

                                contentItem: Text {
                                    text: parent.text
                                    color: "white"
                                    horizontalAlignment: Text.AlignHCenter
                                    verticalAlignment: Text.AlignVCenter
                                }
                            }
                        }

                        Button {
                            Layout.fillWidth: true
                            text: "Tarihi Değiştir"

                            onClicked: dateDialog.open()

                            background: Rectangle {
                                color: "#3974b9"
                                radius: 6
                            }

                            contentItem: Text {
                                text: parent.text
                                color: "white"
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                            }
                        }
                    }
                }
                Button {
                    Layout.fillWidth: true
                    text: "Çıkış Yap"

                    onClicked: {
                        academicianFrame.onLogoutClicked()
                    }
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            Rectangle {
                Layout.fillWidth: true
                height: 75
                color: "white"

                Text {
                    anchors.left: parent.left
                    anchors.leftMargin: 25
                    anchors.verticalCenter: parent.verticalCenter

                    text: "Akademisyen Paneli"
                    color: "#263b60"
                    font.pixelSize: 22
                    font.bold: true
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.margins: 25
                spacing: 20

                Text {
                    text: academicianFrame.activeMenu
                    font.pixelSize: 25
                    font.bold: true
                    color: "#263b60"
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    rowSpacing: 15
                    columnSpacing: 15

                    Repeater {
                        model: [
                            ["Aktif Dersler", "0"],
                            ["Toplam Öğrenci", "0"],
                            ["Not Bekleyen", "0"],
                            ["Duyurular", "0"]
                        ]

                        delegate: Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 130

                            radius: 12
                            color: "white"
                            border.color: "#e1e6ed"

                            Column {
                                anchors.centerIn: parent
                                spacing: 10

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: modelData[0]
                                    color: "#68758a"
                                    font.pixelSize: 15
                                }

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: modelData[1]
                                    color: "#263b60"
                                    font.pixelSize: 27
                                    font.bold: true
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    radius: 12
                    color: "white"
                    border.color: "#e1e6ed"

                    Text {
                        anchors.centerIn: parent
                        text: academicianFrame.contentText
                        color: "#68758a"
                        wrapMode: Text.WordWrap
                    }
                }
            }
        }
    }
}
