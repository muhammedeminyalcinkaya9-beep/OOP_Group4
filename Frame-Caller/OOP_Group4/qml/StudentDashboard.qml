
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: studentDashboard

    signal logoutRequested()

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
                    text: "***"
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
                        "Ders Programım",
                        "Notlarım",
                        "Devamsızlık Bilgilerim",
                        "Ders Kayıt İşlemleri",
                        "Transkript",
                        "Kişisel Bilgilerim",
                        "Duyurular"
                    ]

                    delegate: Button {
                        Layout.fillWidth: true
                        text: modelData

                        background: Rectangle {
                            radius: 6
                            color: "transparent"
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

                Button {
                    Layout.fillWidth: true
                    text: "Çıkış Yap"

                    onClicked: {
                        studentDashboard.logoutRequested()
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

                    text: "Öğrenci Paneli"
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
                    text: "Genel Bakış"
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
                            ["Dönem Ortalaması", "0.00"],
                            ["Toplam Kredi", "0"],
                            ["Alınan Ders", "0"],
                            ["Devamsızlık", "0"]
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
                        text: "Duyurular ve öğrenci bilgileri burada gösterilecek."
                        color: "#68758a"
                        wrapMode: Text.WordWrap
                    }
                }
            }
        }
    }
}
