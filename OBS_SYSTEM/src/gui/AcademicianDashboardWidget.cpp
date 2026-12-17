#include "AcademicianDashboardWidget.h"
#include <QHBoxLayout>
#include <QIntValidator>
#include <QTimer>
#include "UiHelpers.h"
#include "ui_AcademicianDashboard.h"

AcademicianDashboardWidget::AcademicianDashboardWidget(AcademicianMainFrame& academicianFrame,
                                                       SimulationDate& simulationDate,
                                                       QWidget* parent)
    : QWidget(parent),
      ui(new Ui::AcademicianDashboard),
      m_frame(academicianFrame),
      m_simDate(simulationDate),
      m_menuGroup(new QButtonGroup(this)),
      m_currentKey("overview") {
    ui->setupUi(this);
    ui->generalOperationsFrame->hide();
    ui->courseOperationsFrame->hide();
    ui->examOperationsFrame->hide();
    ui->advisorOperationsFrame->hide();
    ui->userOperationsFrame->hide();

    m_menuGroup->setExclusive(true);
    auto bindMenu = [this](QPushButton* btn, const QString& key) {
        m_menuGroup->addButton(btn);
        connect(btn, &QPushButton::clicked, this, [this, key]() { selectSection(key); });
    };

    bindMenu(ui->menuOverviewBtn, "overview");
    bindMenu(ui->menuGeneralBtn, "general");
    bindMenu(ui->menuCalendarBtn, "calendar");
    bindMenu(ui->menuScheduleBtn, "schedule");
    bindMenu(ui->menuExamsBtn, "exams");
    bindMenu(ui->menuAdviseesBtn, "advisees");
    bindMenu(ui->menuApprovalsBtn, "approvals");
    bindMenu(ui->menuGradesBtn, "grades");
    bindMenu(ui->menuAttendanceBtn, "attendance");
    bindMenu(ui->menuTodoBtn, "todo");
    bindMenu(ui->menuPasswordBtn, "password");

    connect(ui->prevDateBtn, &QPushButton::clicked, &m_simDate, &SimulationDate::previousImportantDate);
    connect(ui->nextDateBtn, &QPushButton::clicked, &m_simDate, &SimulationDate::nextImportantDate);
    connect(ui->changeDateBtn, &QPushButton::clicked, this, [this]() {
        UiHelpers::openSimulationDateDialog(this, m_simDate);
    });
    connect(ui->logoutBtn, &QPushButton::clicked, &m_frame, &AcademicianMainFrame::logout);

    connect(ui->gradeCourseCombo, &QComboBox::currentIndexChanged, this, [this]() {
        ui->gradeFeedbackLabel->setVisible(false);
        populateGradesRoster();
    });
    connect(ui->attCourseCombo, &QComboBox::currentIndexChanged, this, [this]() {
        ui->attFeedbackLabel->setVisible(false);
        populateAttendanceRoster();
    });

    connect(ui->addTodoBtn, &QPushButton::clicked, this, [this]() {
        const QVariantMap res = m_frame.addTodo(ui->todoInput->text());
        UiHelpers::setFeedbackLabel(ui->todoFeedbackLabel,
                                    res.value("message").toString(),
                                    res.value("ok").toBool());
        if (res.value("ok").toBool()) {
            ui->todoInput->clear();
            populateTodoSection();
        }
    });
    connect(ui->todoInput, &QLineEdit::returnPressed, ui->addTodoBtn, &QPushButton::click);

    connect(ui->changePassBtn, &QPushButton::clicked, this, [this]() {
        const QString oldP = ui->oldPassEdit->text();
        const QString newP = ui->newPassEdit->text();
        const QString repP = ui->repeatPassEdit->text();
        if (oldP.isEmpty() || newP.isEmpty() || repP.isEmpty()) {
            UiHelpers::setFeedbackLabel(ui->passFeedbackLabel,
                                        QStringLiteral("Lütfen tüm şifre alanlarını doldurun."),
                                        false);
            return;
        }
        if (newP != repP) {
            UiHelpers::setFeedbackLabel(ui->passFeedbackLabel,
                                        QStringLiteral("Yeni şifreler birbiriyle uyuşmuyor."),
                                        false);
            return;
        }
        const QVariantMap res = m_frame.changePassword(oldP, newP);
        const bool ok = res.value("ok").toBool();
        UiHelpers::setFeedbackLabel(ui->passFeedbackLabel, res.value("message").toString(), ok);
        if (ok) {
            ui->oldPassEdit->clear();
            ui->newPassEdit->clear();
            ui->repeatPassEdit->clear();
        }
    });

    connect(&m_frame, &AcademicianMainFrame::sessionOpened, this, &AcademicianDashboardWidget::onSessionOpened);
    connect(&m_frame, &AcademicianMainFrame::summaryChanged, this, &AcademicianDashboardWidget::refreshHeaderAndDate);
    connect(&m_simDate, &SimulationDate::currentDateChanged, this, [this]() {
        refreshHeaderAndDate();
        refreshActiveSection();
    });

    ui->approvalFeedbackLabel->setVisible(false);
    ui->gradeFeedbackLabel->setVisible(false);
    ui->attFeedbackLabel->setVisible(false);
    ui->todoFeedbackLabel->setVisible(false);
    ui->passFeedbackLabel->setVisible(false);
    refreshHeaderAndDate();
}

AcademicianDashboardWidget::~AcademicianDashboardWidget() {
    delete ui;
}

void AcademicianDashboardWidget::onSessionOpened() {
    ui->generalOperationsBtn->setChecked(false);
    ui->courseOperationsBtn->setChecked(false);
    ui->examOperationsBtn->setChecked(false);
    ui->advisorOperationsBtn->setChecked(false);
    ui->userOperationsBtn->setChecked(false);
    ui->generalOperationsFrame->hide();
    ui->courseOperationsFrame->hide();
    ui->examOperationsFrame->hide();
    ui->advisorOperationsFrame->hide();
    ui->userOperationsFrame->hide();
    ui->menuOverviewBtn->setChecked(true);
    ui->approvalFeedbackLabel->setVisible(false);
    ui->gradeFeedbackLabel->setVisible(false);
    ui->attFeedbackLabel->setVisible(false);
    ui->todoFeedbackLabel->setVisible(false);
    ui->todoInput->clear();
    ui->passFeedbackLabel->setVisible(false);
    ui->oldPassEdit->clear();
    ui->newPassEdit->clear();
    ui->repeatPassEdit->clear();
    refreshHeaderAndDate();
    selectSection("overview");
}

void AcademicianDashboardWidget::refreshHeaderAndDate() {
    ui->userNameLabel->setText(m_frame.academicianName());
    ui->simDateValueLabel->setText(m_simDate.currentDate().toString("dd.MM.yyyy"));
    UiHelpers::updatePeriodBadge(ui->periodBadgeLabel, m_simDate);
}

void AcademicianDashboardWidget::selectSection(const QString& key) {
    m_currentKey = key;
    refreshActiveSection();
}

void AcademicianDashboardWidget::refreshActiveSection() {
    if (m_currentKey == "overview") {
        ui->sectionTitleLabel->setText(QStringLiteral("Genel Bakış"));
        ui->contentStack->setCurrentWidget(ui->pageOverview);
        populateOverview();
    } else if (m_currentKey == "approvals") {
        ui->sectionTitleLabel->setText(QStringLiteral("Ders Kayıt Onayları"));
        ui->contentStack->setCurrentWidget(ui->pageApprovals);
        populateApprovalsSection();
    } else if (m_currentKey == "grades") {
        ui->sectionTitleLabel->setText(QStringLiteral("Not Girişi"));
        ui->contentStack->setCurrentWidget(ui->pageGrades);
        reloadGradeCoursesAndRoster();
    } else if (m_currentKey == "attendance") {
        ui->sectionTitleLabel->setText(QStringLiteral("Devamsızlık İşlemleri"));
        ui->contentStack->setCurrentWidget(ui->pageAttendance);
        reloadAttendanceCoursesAndRoster();
    } else if (m_currentKey == "todo") {
        ui->sectionTitleLabel->setText(QStringLiteral("Yapılacaklar Listesi"));
        ui->contentStack->setCurrentWidget(ui->pageTodo);
        populateTodoSection();
    } else if (m_currentKey == "password") {
        ui->sectionTitleLabel->setText(QStringLiteral("Şifre Değiştir"));
        ui->contentStack->setCurrentWidget(ui->pagePassword);
    } else {
        ui->contentStack->setCurrentWidget(ui->pageTable);
        populateTableSection(m_currentKey);
    }
}

void AcademicianDashboardWidget::populateOverview() {
    const QVariantList cards = m_frame.initDashboardCards();
    QLabel* titles[4] = {ui->card1TitleLabel, ui->card2TitleLabel, ui->card3TitleLabel, ui->card4TitleLabel};
    QLabel* values[4] = {ui->card1ValueLabel, ui->card2ValueLabel, ui->card3ValueLabel, ui->card4ValueLabel};
    for (int i = 0; i < 4 && i < cards.size(); ++i) {
        const QVariantMap m = cards[i].toMap();
        titles[i]->setText(m.value("title").toString());
        values[i]->setText(m.value("value").toString());
    }
}

void AcademicianDashboardWidget::populateTableSection(const QString& key) {
    if (key == "general") {
        ui->sectionTitleLabel->setText(QStringLiteral("Genel Bilgiler"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"label", "Bilgi"}, {"value", "Değer"}},
                                     m_frame.viewGeneralInfo());
    } else if (key == "calendar") {
        ui->sectionTitleLabel->setText(QStringLiteral("Akademik Takvim"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"date", "Tarih"}, {"title", "Etkinlik"}},
                                     m_frame.viewAcademicCalendar());
    } else if (key == "schedule") {
        ui->sectionTitleLabel->setText(QStringLiteral("Ders Programım"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Ders Kodu"},
                                      {"name", "Ders Adı"},
                                      {"day", "Gün"},
                                      {"time", "Saat"},
                                      {"room", "Derslik"}},
                                     m_frame.viewCourseSchedule());
    } else if (key == "exams") {
        ui->sectionTitleLabel->setText(QStringLiteral("Sınav Programı"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Ders Kodu"},
                                      {"name", "Ders Adı / Tür"},
                                      {"examDate", "Sınav Tarihi"},
                                      {"room", "Derslik"}},
                                     m_frame.viewExamSchedule());
    } else if (key == "advisees") {
        ui->sectionTitleLabel->setText(QStringLiteral("Danışman Öğrencilerim"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"studentNo", "Öğrenci No"},
                                      {"name", "Ad Soyad"},
                                      {"faculty", "Bölüm"}},
                                     m_frame.viewAdvisees(),
                                     QStringLiteral("Danışmanlığını yaptığınız öğrenci bulunmuyor."));
    }
}

void AcademicianDashboardWidget::populateApprovalsSection() {
    const QVariantList rows = m_frame.viewPendingRegistrations();
    QTableWidget* table = ui->approvalsTable;
    table->clear();
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"Öğrenci No", "Ad Soyad", "Ders", "Kredi", "İşlem"});
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(48);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(2, QHeaderView::Stretch);
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(4, QHeaderView::Fixed);
    table->setColumnWidth(4, 195);

    if (rows.isEmpty()) {
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(QStringLiteral("Onay bekleyen ders kaydı bulunmuyor."));
        empty->setForeground(QColor("#68758a"));
        table->setItem(0, 0, empty);
        table->setSpan(0, 0, 1, 5);
        return;
    }

    table->clearSpans();
    table->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        const QVariantMap m = rows[r].toMap();
        const QString stuNo = m.value("studentNo").toString();
        const QString code = m.value("courseCode").toString();
        table->setItem(r, 0, new QTableWidgetItem(stuNo));
        table->setItem(r, 1, new QTableWidgetItem(m.value("name").toString()));
        table->setItem(r, 2, new QTableWidgetItem(code + " - " + m.value("courseName").toString()));
        table->setItem(r, 3, new QTableWidgetItem(m.value("credit").toString()));

        auto* cell = new QWidget(table);
        auto* lay = new QHBoxLayout(cell);
        lay->setContentsMargins(6, 4, 6, 4);
        lay->setSpacing(6);
        auto* okBtn = UiHelpers::makeTableButton(QStringLiteral("Onayla"), "#1f8f4e", "#18733e");
        auto* rejBtn = UiHelpers::makeTableButton(QStringLiteral("Reddet"), "#d33b3b", "#b22d2d");

        connect(okBtn, &QPushButton::clicked, this, [this, stuNo, code]() {
            const QVariantMap res = m_frame.approveCourseRegistration(stuNo, code, true);
            UiHelpers::setFeedbackLabel(ui->approvalFeedbackLabel,
                                        res.value("message").toString(),
                                        res.value("ok").toBool());
            QTimer::singleShot(0, this, [this]() { populateApprovalsSection(); });
        });
        connect(rejBtn, &QPushButton::clicked, this, [this, stuNo, code]() {
            const QVariantMap res = m_frame.approveCourseRegistration(stuNo, code, false);
            UiHelpers::setFeedbackLabel(ui->approvalFeedbackLabel,
                                        res.value("message").toString(),
                                        res.value("ok").toBool());
            QTimer::singleShot(0, this, [this]() { populateApprovalsSection(); });
        });
        lay->addWidget(okBtn);
        lay->addWidget(rejBtn);
        table->setCellWidget(r, 4, cell);
    }
}

void AcademicianDashboardWidget::reloadGradeCoursesAndRoster() {
    const QString prevCode = ui->gradeCourseCombo->currentData().toString();
    ui->gradeCourseCombo->blockSignals(true);
    ui->gradeCourseCombo->clear();

    const QVariantList courses = m_frame.viewGivenCourses();
    int restoreIdx = 0;
    for (int i = 0; i < courses.size(); ++i) {
        const QVariantMap c = courses[i].toMap();
        const QString code = c.value("code").toString();
        ui->gradeCourseCombo->addItem(code + " - " + c.value("name").toString(), code);
        if (code == prevCode)
            restoreIdx = i;
    }
    if (ui->gradeCourseCombo->count() > 0)
        ui->gradeCourseCombo->setCurrentIndex(restoreIdx);
    ui->gradeCourseCombo->blockSignals(false);
    populateGradesRoster();
}

void AcademicianDashboardWidget::populateGradesRoster() {
    const QString courseCode = ui->gradeCourseCombo->currentData().toString();
    const QVariantList rows = m_frame.viewCourseRoster(courseCode);

    QTableWidget* table = ui->gradesTable;
    table->clear();
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({"Öğrenci No", "Ad Soyad", "Vize", "Final", "Ort. / Harf", "İşlem"});
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(50);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::Fixed);
    table->setColumnWidth(2, 95);
    header->setSectionResizeMode(3, QHeaderView::Fixed);
    table->setColumnWidth(3, 95);
    header->setSectionResizeMode(4, QHeaderView::Fixed);
    table->setColumnWidth(4, 115);
    header->setSectionResizeMode(5, QHeaderView::Fixed);
    table->setColumnWidth(5, 105);

    if (rows.isEmpty()) {
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(QStringLiteral("Bu derse kayıtlı aktif öğrenci bulunmuyor."));
        empty->setForeground(QColor("#68758a"));
        table->setItem(0, 0, empty);
        table->setSpan(0, 0, 1, 6);
        return;
    }

    table->clearSpans();
    table->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        const QVariantMap m = rows[r].toMap();
        const QString stuNo = m.value("studentNo").toString();
        table->setItem(r, 0, new QTableWidgetItem(stuNo));
        table->setItem(r, 1, new QTableWidgetItem(m.value("name").toString()));

        auto* midEdit = new QLineEdit(m.value("midterm").toString(), table);
        midEdit->setPlaceholderText("0-100");
        midEdit->setValidator(new QIntValidator(0, 100, midEdit));
        auto* midWrap = new QWidget(table);
        auto* midLay = new QHBoxLayout(midWrap);
        midLay->setContentsMargins(6, 6, 6, 6);
        midLay->addWidget(midEdit);
        table->setCellWidget(r, 2, midWrap);

        auto* finEdit = new QLineEdit(m.value("finalExam").toString(), table);
        finEdit->setPlaceholderText("0-100");
        finEdit->setValidator(new QIntValidator(0, 100, finEdit));
        auto* finWrap = new QWidget(table);
        auto* finLay = new QHBoxLayout(finWrap);
        finLay->setContentsMargins(6, 6, 6, 6);
        finLay->addWidget(finEdit);
        table->setCellWidget(r, 3, finWrap);

        table->setItem(r, 4, new QTableWidgetItem(
                                 m.value("average").toString() + " / " + m.value("letter").toString()));

        auto* btnWrap = new QWidget(table);
        auto* btnLay = new QHBoxLayout(btnWrap);
        btnLay->setContentsMargins(6, 6, 6, 6);
        auto* saveBtn = UiHelpers::makeTableButton(QStringLiteral("Kaydet"));
        connect(saveBtn, &QPushButton::clicked, this, [this, stuNo, courseCode, midEdit, finEdit]() {
            const QString midText = midEdit->text().trimmed();
            const QString finText = finEdit->text().trimmed();
            if (midText.isEmpty() && finText.isEmpty()) {
                UiHelpers::setFeedbackLabel(ui->gradeFeedbackLabel,
                                            QStringLiteral("Lütfen en az bir not (vize veya final) girin."),
                                            false);
                return;
            }
            const double midVal = midText.isEmpty() ? -1.0 : midText.toDouble();
            const double finVal = finText.isEmpty() ? -1.0 : finText.toDouble();
            const QVariantMap res = m_frame.enterGrades(stuNo, courseCode, midVal, finVal);
            const bool ok = res.value("ok").toBool();
            UiHelpers::setFeedbackLabel(ui->gradeFeedbackLabel, res.value("message").toString(), ok);
            if (ok)
                QTimer::singleShot(0, this, [this]() { populateGradesRoster(); });
        });
        btnLay->addWidget(saveBtn);
        table->setCellWidget(r, 5, btnWrap);
    }
}

void AcademicianDashboardWidget::reloadAttendanceCoursesAndRoster() {
    const QString prevCode = ui->attCourseCombo->currentData().toString();
    ui->attCourseCombo->blockSignals(true);
    ui->attCourseCombo->clear();

    const QVariantList courses = m_frame.viewGivenCourses();
    int restoreIdx = 0;
    for (int i = 0; i < courses.size(); ++i) {
        const QVariantMap c = courses[i].toMap();
        const QString code = c.value("code").toString();
        ui->attCourseCombo->addItem(code + " - " + c.value("name").toString(), code);
        if (code == prevCode)
            restoreIdx = i;
    }
    if (ui->attCourseCombo->count() > 0)
        ui->attCourseCombo->setCurrentIndex(restoreIdx);
    ui->attCourseCombo->blockSignals(false);
    populateAttendanceRoster();
}

void AcademicianDashboardWidget::populateAttendanceRoster() {
    const QString courseCode = ui->attCourseCombo->currentData().toString();
    const QVariantList rows = m_frame.viewCourseRoster(courseCode);

    QTableWidget* table = ui->attendanceTable;
    table->clear();
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"Öğrenci No", "Ad Soyad", "Devamsızlık", "Eklenecek Saat", "İşlem"});
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(50);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::Fixed);
    table->setColumnWidth(2, 130);
    header->setSectionResizeMode(3, QHeaderView::Fixed);
    table->setColumnWidth(3, 125);
    header->setSectionResizeMode(4, QHeaderView::Fixed);
    table->setColumnWidth(4, 100);

    if (rows.isEmpty()) {
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(QStringLiteral("Bu derse kayıtlı aktif öğrenci bulunmuyor."));
        empty->setForeground(QColor("#68758a"));
        table->setItem(0, 0, empty);
        table->setSpan(0, 0, 1, 5);
        return;
    }

    table->clearSpans();
    table->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        const QVariantMap m = rows[r].toMap();
        const QString stuNo = m.value("studentNo").toString();
        table->setItem(r, 0, new QTableWidgetItem(stuNo));
        table->setItem(r, 1, new QTableWidgetItem(m.value("name").toString()));
        table->setItem(r, 2, new QTableWidgetItem(
                                 m.value("absentHours").toString() + " / " +
                                 m.value("totalHours").toString() + " saat"));

        auto* hoursEdit = new QLineEdit(table);
        hoursEdit->setPlaceholderText("Saat");
        hoursEdit->setValidator(new QIntValidator(1, 99, hoursEdit));
        auto* hWrap = new QWidget(table);
        auto* hLay = new QHBoxLayout(hWrap);
        hLay->setContentsMargins(6, 6, 6, 6);
        hLay->addWidget(hoursEdit);
        table->setCellWidget(r, 3, hWrap);

        auto* btnWrap = new QWidget(table);
        auto* btnLay = new QHBoxLayout(btnWrap);
        btnLay->setContentsMargins(6, 6, 6, 6);
        auto* addBtn = UiHelpers::makeTableButton(QStringLiteral("Ekle"), "#3974b9", "#2e609b");
        connect(addBtn, &QPushButton::clicked, this, [this, stuNo, courseCode, hoursEdit]() {
            const int h = hoursEdit->text().trimmed().toInt();
            const QVariantMap res = m_frame.recordAttendance(stuNo, courseCode, h);
            const bool ok = res.value("ok").toBool();
            UiHelpers::setFeedbackLabel(ui->attFeedbackLabel, res.value("message").toString(), ok);
            if (ok)
                QTimer::singleShot(0, this, [this]() { populateAttendanceRoster(); });
        });
        btnLay->addWidget(addBtn);
        table->setCellWidget(r, 4, btnWrap);
    }
}

void AcademicianDashboardWidget::populateTodoSection() {
    const QVariantList rows = m_frame.viewTodoList();
    QTableWidget* table = ui->todoTable;
    table->clear();
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"#", "Görev", "Durum", "İşlem"});
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(44);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::Fixed);
    table->setColumnWidth(0, 55);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::Fixed);
    table->setColumnWidth(2, 110);
    header->setSectionResizeMode(3, QHeaderView::Fixed);
    table->setColumnWidth(3, 100);

    if (rows.isEmpty()) {
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(QStringLiteral("Yapılacak görev bulunmuyor."));
        empty->setForeground(QColor("#68758a"));
        table->setItem(0, 0, empty);
        table->setSpan(0, 0, 1, 4);
        return;
    }

    table->clearSpans();
    table->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        const QVariantMap m = rows[r].toMap();
        const int idx = m.value("index").toInt();
        table->setItem(r, 0, new QTableWidgetItem(QString::number(idx)));
        table->setItem(r, 1, new QTableWidgetItem(m.value("text").toString()));
        table->setItem(r, 2, new QTableWidgetItem(m.value("status").toString()));

        auto* cell = new QWidget(table);
        auto* lay = new QHBoxLayout(cell);
        lay->setContentsMargins(8, 4, 8, 4);
        auto* delBtn = UiHelpers::makeTableButton(QStringLiteral("Sil"), "#d33b3b", "#b22d2d");
        connect(delBtn, &QPushButton::clicked, this, [this, idx]() {
            const QVariantMap res = m_frame.removeTodo(idx);
            UiHelpers::setFeedbackLabel(ui->todoFeedbackLabel,
                                        res.value("message").toString(),
                                        res.value("ok").toBool());
            QTimer::singleShot(0, this, [this]() { populateTodoSection(); });
        });
        lay->addWidget(delBtn);
        table->setCellWidget(r, 3, cell);
    }
}
