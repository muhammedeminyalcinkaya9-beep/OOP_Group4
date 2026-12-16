import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: studentDashboard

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
            Layout.preferredWidth: 250
            Layout.fillHeight: true
            color: "#263b60"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 18
                spacing: 12

                Text {
                    text: "OBS Öğrenci"
                    color: "white"
                    font.pixelSize: 22
                    font.bold: true
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 1
                    color: "#526581"
                }

                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    contentWidth: availableWidth
                    ScrollBar.horizontal.policy: ScrollBar.AlwaysOff

                    ColumnLayout {
                        width: parent.width
                        spacing: 6

                        Repeater {
                            model: [
                                "Genel Bakış",
                                "Ders Programım",
                                "Sınav Takvimi",
                                "Notlarım",
                                "Devamsızlık Bilgilerim",
                                "Ders Kayıt İşlemleri",
                                "Dönem Ortalamaları",
                                "Transkript",
                                "Danışman Bilgisi",
                                "Kişisel Bilgilerim",
                                "Akademik Takvim",
                                "Şifre Değiştir",
                                "Yapılacaklar Listesi"
                            ]

                            delegate: Button {
                                Layout.fillWidth: true
                                Layout.preferredHeight: 36
                                text: modelData

                                onClicked: {
                                    studentFrame.onMenuSelected(modelData)
                                }

                                background: Rectangle {
                                    radius: 6
                                    color: studentFrame.activeMenu === modelData ? "#3974b9" : "transparent"
                                }

                                contentItem: Text {
                                    text: parent.text
                                    color: "white"
                                    font.pixelSize: 13
                                    verticalAlignment: Text.AlignVCenter
                                    elide: Text.ElideRight
                                    leftPadding: 6
                                }
                            }
                        }
                    }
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
                        studentFrame.onLogoutClicked()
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

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 25
                    anchors.rightMargin: 25

                    Column {
                        spacing: 2

                        Text {
                            text: "Öğrenci Paneli"
                            color: "#263b60"
                            font.pixelSize: 22
                            font.bold: true
                        }

                        Text {
                            text: studentFrame.studentDisplayName
                            color: "#68758a"
                            font.pixelSize: 13
                            visible: studentFrame.studentDisplayName !== ""
                        }
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Rectangle {
                        radius: 14
                        color: simulationDate.courseRegistrationOpen ? "#e8f5e9" : "#eef2f7"
                        border.color: simulationDate.courseRegistrationOpen ? "#a5d6a7" : "#d0d7e2"
                        implicitWidth: periodLabel.implicitWidth + 24
                        implicitHeight: 32

                        Text {
                            id: periodLabel
                            anchors.centerIn: parent
                            text: simulationDate.activePeriodStatus
                            color: simulationDate.courseRegistrationOpen ? "#2e7d32" : "#263b60"
                            font.pixelSize: 13
                            font.bold: true
                        }
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.margins: 25
                spacing: 16

                Text {
                    text: studentFrame.activeMenu
                    font.pixelSize: 24
                    font.bold: true
                    color: "#263b60"
                }

                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    rowSpacing: 14
                    columnSpacing: 14
                    visible: studentFrame.activeMenu === "Genel Bakış"

                    Repeater {
                        model: [
                            ["AGNO", studentFrame.agnoText],
                            ["Tamamlanan Kredi", studentFrame.totalCreditsText],
                            ["Aktif Ders", studentFrame.activeCoursesText],
                            ["Toplam Devamsızlık", studentFrame.totalAbsencesText]
                        ]

                        delegate: Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 115

                            radius: 12
                            color: "white"
                            border.color: "#e1e6ed"

                            Column {
                                anchors.centerIn: parent
                                spacing: 8

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: modelData[0]
                                    color: "#68758a"
                                    font.pixelSize: 14
                                }

                                Text {
                                    anchors.horizontalCenter: parent.horizontalCenter
                                    text: modelData[1]
                                    color: "#263b60"
                                    font.pixelSize: 26
                                    font.bold: true
                                }
                            }
                        }
                    }
                }

                // 1) DERS KAYIT ISLEMLERI EKRANI
                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 12
                    visible: studentFrame.activeMenu === "Ders Kayıt İşlemleri"

                    Rectangle {
                        Layout.fillWidth: true
                        implicitHeight: regBannerText.implicitHeight + 20
                        radius: 10
                        color: studentFrame.courseRegistrationOpen ? "#e8f5e9" : "#fdecea"
                        border.color: studentFrame.courseRegistrationOpen ? "#a5d6a7" : "#f5c2c0"

                        Text {
                            id: regBannerText
                            anchors.fill: parent
                            anchors.margins: 10
                            text: studentFrame.registrationStatusText
                            color: studentFrame.courseRegistrationOpen ? "#1b5e20" : "#b71c1c"
                            font.pixelSize: 13
                            font.bold: true
                            wrapMode: Text.WordWrap
                        }
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        implicitHeight: regFeedbackText.implicitHeight + 16
                        radius: 8
                        visible: studentFrame.actionFeedback !== ""
                        color: studentFrame.actionFeedbackIsError ? "#fdecea" : "#e8f5e9"
                        border.color: studentFrame.actionFeedbackIsError ? "#f5c2c0" : "#a5d6a7"

                        Text {
                            id: regFeedbackText
                            anchors.fill: parent
                            anchors.margins: 8
                            text: studentFrame.actionFeedback
                            color: studentFrame.actionFeedbackIsError ? "#b71c1c" : "#1b5e20"
                            font.pixelSize: 13
                            wrapMode: Text.WordWrap
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        spacing: 14

                        Rectangle {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            radius: 12
                            color: "white"
                            border.color: "#e1e6ed"

                            ColumnLayout {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 10

                                Text {
                                    text: "Alınabilecek Dersler"
                                    color: "#263b60"
                                    font.pixelSize: 16
                                    font.bold: true
                                }

                                ScrollView {
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true
                                    clip: true
                                    contentWidth: availableWidth

                                    ColumnLayout {
                                        width: parent.width
                                        spacing: 8

                                        Text {
                                            Layout.fillWidth: true
                                            visible: studentFrame.availableCourses.length === 0
                                            text: "Alınabilecek uygun ders bulunamadı."
                                            color: "#68758a"
                                            font.pixelSize: 14
                                            wrapMode: Text.WordWrap
                                        }

                                        Repeater {
                                            model: studentFrame.availableCourses

                                            delegate: Rectangle {
                                                Layout.fillWidth: true
                                                implicitHeight: Math.max(44, courseItemLabel.implicitHeight + 16)
                                                radius: 8
                                                color: "#f8fafc"
                                                border.color: "#e2e8f0"

                                                RowLayout {
                                                    anchors.fill: parent
                                                    anchors.margins: 8
                                                    spacing: 8

                                                    Text {
                                                        id: courseItemLabel
                                                        Layout.fillWidth: true
                                                        text: modelData
                                                        color: "#263b60"
                                                        font.pixelSize: 13
                                                        wrapMode: Text.WordWrap
                                                    }

                                                    Button {
                                                        text: "+ Ekle"
                                                        enabled: studentFrame.courseRegistrationOpen
                                                        onClicked: studentFrame.addCourse(modelData)

                                                        background: Rectangle {
                                                            radius: 6
                                                            color: parent.enabled ? "#3974b9" : "#cbd5e1"
                                                        }

                                                        contentItem: Text {
                                                            text: parent.text
                                                            color: "white"
                                                            font.pixelSize: 12
                                                            font.bold: true
                                                            horizontalAlignment: Text.AlignHCenter
                                                            verticalAlignment: Text.AlignVCenter
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            spacing: 12

                            Rectangle {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                                radius: 12
                                color: "white"
                                border.color: "#e1e6ed"

                                ColumnLayout {
                                    anchors.fill: parent
                                    anchors.margins: 16
                                    spacing: 10

                                    Text {
                                        text: "Seçilen Dersler"
                                        color: "#263b60"
                                        font.pixelSize: 16
                                        font.bold: true
                                    }

                                    ScrollView {
                                        Layout.fillWidth: true
                                        Layout.fillHeight: true
                                        clip: true
                                        contentWidth: availableWidth

                                        ColumnLayout {
                                            width: parent.width
                                            spacing: 8

                                            Text {
                                                Layout.fillWidth: true
                                                visible: studentFrame.selectedCourses.length === 0
                                                text: "Henüz ders seçilmedi."
                                                color: "#68758a"
                                                font.pixelSize: 14
                                                wrapMode: Text.WordWrap
                                            }

                                            Repeater {
                                                model: studentFrame.selectedCourses

                                                delegate: Rectangle {
                                                    Layout.fillWidth: true
                                                    implicitHeight: 44
                                                    radius: 8
                                                    color: "#f8fafc"
                                                    border.color: "#e2e8f0"

                                                    RowLayout {
                                                        anchors.fill: parent
                                                        anchors.margins: 8
                                                        spacing: 8

                                                        Text {
                                                            Layout.fillWidth: true
                                                            text: modelData
                                                            color: "#263b60"
                                                            font.pixelSize: 14
                                                            font.bold: true
                                                        }

                                                        Button {
                                                            text: "Çıkar"
                                                            enabled: studentFrame.courseRegistrationOpen
                                                            onClicked: studentFrame.removeCourse(modelData)

                                                            background: Rectangle {
                                                                radius: 6
                                                                color: parent.enabled ? "#d33b3b" : "#cbd5e1"
                                                            }

                                                            contentItem: Text {
                                                                text: parent.text
                                                                color: "white"
                                                                font.pixelSize: 12
                                                                font.bold: true
                                                                horizontalAlignment: Text.AlignHCenter
                                                                verticalAlignment: Text.AlignVCenter
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }

                                    Button {
                                        Layout.fillWidth: true
                                        Layout.preferredHeight: 44
                                        text: "Danışman Onayına Gönder"
                                        enabled: studentFrame.courseRegistrationOpen && studentFrame.selectedCourses.length > 0
                                        onClicked: studentFrame.submitCourseRegistration()

                                        background: Rectangle {
                                            radius: 8
                                            color: parent.enabled ? "#263b60" : "#cbd5e1"
                                        }

                                        contentItem: Text {
                                            text: parent.text
                                            color: "white"
                                            font.pixelSize: 14
                                            font.bold: true
                                            horizontalAlignment: Text.AlignHCenter
                                            verticalAlignment: Text.AlignVCenter
                                        }
                                    }
                                }
                            }

                            Rectangle {
                                Layout.fillWidth: true
                                Layout.preferredHeight: 165
                                radius: 12
                                color: "white"
                                border.color: "#e1e6ed"

                                ColumnLayout {
                                    anchors.fill: parent
                                    anchors.margins: 14
                                    spacing: 8

                                    Text {
                                        text: "Danışman Onayı Bekleyen Dersler (PENDING)"
                                        color: "#263b60"
                                        font.pixelSize: 15
                                        font.bold: true
                                    }

                                    ScrollView {
                                        Layout.fillWidth: true
                                        Layout.fillHeight: true
                                        clip: true
                                        contentWidth: availableWidth

                                        ColumnLayout {
                                            width: parent.width
                                            spacing: 6

                                            Text {
                                                Layout.fillWidth: true
                                                visible: studentFrame.pendingCourses.length === 0
                                                text: "Onay bekleyen ders bulunmuyor."
                                                color: "#68758a"
                                                font.pixelSize: 13
                                            }

                                            Repeater {
                                                model: studentFrame.pendingCourses

                                                delegate: Rectangle {
                                                    Layout.fillWidth: true
                                                    implicitHeight: 36
                                                    radius: 8
                                                    color: "#fff8e1"
                                                    border.color: "#ffe082"

                                                    RowLayout {
                                                        anchors.fill: parent
                                                        anchors.leftMargin: 10
                                                        anchors.rightMargin: 10

                                                        Text {
                                                            Layout.fillWidth: true
                                                            text: modelData
                                                            color: "#263b60"
                                                            font.pixelSize: 13
                                                            font.bold: true
                                                        }

                                                        Text {
                                                            text: "Onay Bekliyor"
                                                            color: "#b26a00"
                                                            font.pixelSize: 12
                                                            font.bold: true
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                // 2) SIFRE DEGISTIR EKRANI
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    radius: 12
                    color: "white"
                    border.color: "#e1e6ed"
                    visible: studentFrame.activeMenu === "Şifre Değiştir"

                    ColumnLayout {
                        anchors.top: parent.top
                        anchors.left: parent.left
                        anchors.margins: 24
                        width: Math.min(420, parent.width - 48)
                        spacing: 14

                        Text {
                            text: "Hesap Şifresi Güncelleme"
                            color: "#263b60"
                            font.pixelSize: 17
                            font.bold: true
                        }

                        TextField {
                            id: oldPassField
                            Layout.fillWidth: true
                            placeholderText: "Mevcut Şifre"
                            echoMode: TextInput.Password
                        }

                        TextField {
                            id: newPassField
                            Layout.fillWidth: true
                            placeholderText: "Yeni Şifre"
                            echoMode: TextInput.Password
                        }

                        TextField {
                            id: confirmPassField
                            Layout.fillWidth: true
                            placeholderText: "Yeni Şifre (Tekrar)"
                            echoMode: TextInput.Password
                        }

                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 44
                            text: "Şifreyi Güncelle"

                            onClicked: {
                                studentFrame.changePassword(
                                    oldPassField.text,
                                    newPassField.text,
                                    confirmPassField.text
                                )
                                if (!studentFrame.actionFeedbackIsError && studentFrame.actionFeedback !== "") {
                                    oldPassField.text = ""
                                    newPassField.text = ""
                                    confirmPassField.text = ""
                                }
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

                        Text {
                            Layout.fillWidth: true
                            visible: studentFrame.actionFeedback !== ""
                            text: studentFrame.actionFeedback
                            color: studentFrame.actionFeedbackIsError ? "#d33b3b" : "#1b5e20"
                            font.pixelSize: 13
                            wrapMode: Text.WordWrap
                        }
                    }
                }

                // 3) YAPILACAKLAR LISTESI EKRANI
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    radius: 12
                    color: "white"
                    border.color: "#e1e6ed"
                    visible: studentFrame.activeMenu === "Yapılacaklar Listesi"

                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 20
                        spacing: 12

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 10

                            TextField {
                                id: todoInputField
                                Layout.fillWidth: true
                                placeholderText: "Yeni görev yazın..."
                                onAccepted: {
                                    studentFrame.addTodoTask(todoInputField.text)
                                    if (!studentFrame.actionFeedbackIsError)
                                        todoInputField.text = ""
                                }
                            }

                            Button {
                                Layout.preferredHeight: 38
                                Layout.preferredWidth: 110
                                text: "Görev Ekle"

                                onClicked: {
                                    studentFrame.addTodoTask(todoInputField.text)
                                    if (!studentFrame.actionFeedbackIsError)
                                        todoInputField.text = ""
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
                        }

                        Text {
                            Layout.fillWidth: true
                            visible: studentFrame.actionFeedback !== ""
                            text: studentFrame.actionFeedback
                            color: studentFrame.actionFeedbackIsError ? "#d33b3b" : "#1b5e20"
                            font.pixelSize: 13
                        }

                        ScrollView {
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            clip: true
                            contentWidth: availableWidth

                            ColumnLayout {
                                width: parent.width
                                spacing: 8

                                Text {
                                    Layout.fillWidth: true
                                    visible: studentFrame.todoItems.length === 0
                                    text: "Yapılacak görev yok."
                                    color: "#68758a"
                                    font.pixelSize: 14
                                }

                                Repeater {
                                    model: studentFrame.todoItems

                                    delegate: Rectangle {
                                        Layout.fillWidth: true
                                        implicitHeight: Math.max(44, todoItemLabel.implicitHeight + 16)
                                        radius: 8
                                        color: "#f8fafc"
                                        border.color: "#e2e8f0"

                                        RowLayout {
                                            anchors.fill: parent
                                            anchors.margins: 8
                                            spacing: 10

                                            Text {
                                                id: todoItemLabel
                                                Layout.fillWidth: true
                                                text: (index + 1) + ". " + modelData
                                                color: "#263b60"
                                                font.pixelSize: 14
                                                wrapMode: Text.WordWrap
                                            }

                                            Button {
                                                text: "Sil"
                                                onClicked: studentFrame.removeTodoTask(index)

                                                background: Rectangle {
                                                    radius: 6
                                                    color: "#d33b3b"
                                                }

                                                contentItem: Text {
                                                    text: parent.text
                                                    color: "white"
                                                    font.pixelSize: 12
                                                    font.bold: true
                                                    horizontalAlignment: Text.AlignHCenter
                                                    verticalAlignment: Text.AlignVCenter
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                // 4) DIGER TUM OKUMA EKRANLARI (VARSAYILAN)
                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    spacing: 12
                    visible: studentFrame.activeMenu !== "Ders Kayıt İşlemleri" &&
                             studentFrame.activeMenu !== "Şifre Değiştir" &&
                             studentFrame.activeMenu !== "Yapılacaklar Listesi"

                    Flow {
                        Layout.fillWidth: true
                        spacing: 8
                        visible: studentFrame.activeMenu === "Notlarım" &&
                                 studentFrame.activeCourseCodes.length > 0

                        Repeater {
                            model: studentFrame.activeCourseCodes

                            delegate: Button {
                                text: modelData
                                onClicked: studentFrame.selectGradeCourse(modelData)

                                background: Rectangle {
                                    radius: 16
                                    color: studentFrame.selectedGradeCourse === modelData ? "#263b60" : "white"
                                    border.color: studentFrame.selectedGradeCourse === modelData ? "#263b60" : "#cbd5e1"
                                }

                                contentItem: Text {
                                    text: parent.text
                                    color: studentFrame.selectedGradeCourse === modelData ? "white" : "#263b60"
                                    font.pixelSize: 13
                                    font.bold: studentFrame.selectedGradeCourse === modelData
                                    horizontalAlignment: Text.AlignHCenter
                                    verticalAlignment: Text.AlignVCenter
                                    leftPadding: 10
                                    rightPadding: 10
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

                        ScrollView {
                            anchors.fill: parent
                            anchors.margins: 20
                            clip: true
                            contentWidth: availableWidth

                            Text {
                                width: parent.width
                                text: studentFrame.contentText
                                color: "#263b60"
                                font.pixelSize: 15
                                lineHeight: 1.35
                                wrapMode: Text.WordWrap
                            }
                        }
                    }
                }
            }
        }
    }
}
