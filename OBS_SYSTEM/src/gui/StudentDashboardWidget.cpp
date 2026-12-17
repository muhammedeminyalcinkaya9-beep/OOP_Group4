#include "StudentDashboardWidget.h"
#include <QHBoxLayout>
#include <QTimer>
#include "UiHelpers.h"
#include "ui_StudentDashboard.h"

StudentDashboardWidget::StudentDashboardWidget(StudentMainFrame& studentFrame,
                                               SimulationDate& simulationDate,
                                               QWidget* parent)
    : QWidget(parent),
      ui(new Ui::StudentDashboard),
      m_frame(studentFrame),
      m_simDate(simulationDate),
      m_menuGroup(new QButtonGroup(this)),
      m_currentKey("overview") {


    ui->setupUi(this);
    ui->generalOperationsFrame->hide();
    ui->courseAndSemesterOperationsFrame->hide();
    ui->userOperationsFrame->hide();


    m_menuGroup->setExclusive(true);
    auto bindMenu = [this](QPushButton* btn, const QString& key) {
        m_menuGroup->addButton(btn);
        connect(btn, &QPushButton::clicked, this, [this, key]() { selectSection(key); });
    };

    bindMenu(ui->menuOverviewBtn, "overview");
    bindMenu(ui->menuGeneralBtn, "general");
    bindMenu(ui->menuCalendarBtn, "calendar");
    bindMenu(ui->menuAdvisorBtn, "advisor");
    bindMenu(ui->menuScheduleBtn, "schedule");
    bindMenu(ui->menuExamsBtn, "exams");
    bindMenu(ui->menuGradesBtn, "grades");
    bindMenu(ui->menuRegisterBtn, "register");
    bindMenu(ui->menuGpaBtn, "gpa");
    bindMenu(ui->menuTranscriptBtn, "transcript");
    bindMenu(ui->menuAttendanceBtn, "attendance");
    bindMenu(ui->menuTodoBtn, "todo");
    bindMenu(ui->menuPasswordBtn, "password");

    connect(ui->prevDateBtn, &QPushButton::clicked, &m_simDate, &SimulationDate::previousImportantDate);
    connect(ui->nextDateBtn, &QPushButton::clicked, &m_simDate, &SimulationDate::nextImportantDate);
    connect(ui->changeDateBtn, &QPushButton::clicked, this, [this]() {
        UiHelpers::openSimulationDateDialog(this, m_simDate);
    });
    connect(ui->logoutBtn, &QPushButton::clicked, &m_frame, &StudentMainFrame::logout);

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

    connect(&m_frame, &StudentMainFrame::sessionOpened, this, &StudentDashboardWidget::onSessionOpened);
    connect(&m_frame, &StudentMainFrame::summaryChanged, this, &StudentDashboardWidget::refreshHeaderAndDate);
    connect(&m_simDate, &SimulationDate::currentDateChanged, this, [this]() {
        refreshHeaderAndDate();
        refreshActiveSection();
    });

    ui->regFeedbackLabel->setVisible(false);
    ui->todoFeedbackLabel->setVisible(false);
    ui->passFeedbackLabel->setVisible(false);
    refreshHeaderAndDate();
}

StudentDashboardWidget::~StudentDashboardWidget() {
    delete ui;
}

void StudentDashboardWidget::onSessionOpened() {
    ui->pushButton->setChecked(false);
    ui->courseAndSemesterOperationsBtn->setChecked(false);
    ui->userOperationsBtn->setChecked(false);
    ui->generalOperationsFrame->hide();
    ui->courseAndSemesterOperationsFrame->hide();
    ui->userOperationsFrame->hide();
    ui->menuOverviewBtn->setChecked(true);
    ui->regFeedbackLabel->clear();
    ui->regFeedbackLabel->setVisible(false);
    ui->todoFeedbackLabel->clear();
    ui->todoFeedbackLabel->setVisible(false);
    ui->todoInput->clear();
    ui->passFeedbackLabel->clear();
    ui->passFeedbackLabel->setVisible(false);
    ui->oldPassEdit->clear();
    ui->newPassEdit->clear();
    ui->repeatPassEdit->clear();
    refreshHeaderAndDate();
    selectSection("overview");
}

void StudentDashboardWidget::refreshHeaderAndDate() {
    ui->userNameLabel->setText(m_frame.studentName());
    ui->simDateValueLabel->setText(m_simDate.currentDate().toString("dd.MM.yyyy"));
    UiHelpers::updatePeriodBadge(ui->periodBadgeLabel, m_simDate);
}

void StudentDashboardWidget::selectSection(const QString& key) {
    m_currentKey = key;
    refreshActiveSection();
}

void StudentDashboardWidget::refreshActiveSection() {
    if (m_currentKey == "overview") {
        ui->sectionTitleLabel->setText(QStringLiteral("Genel Bakış"));
        ui->contentStack->setCurrentWidget(ui->pageOverview);
        populateOverview();
    } else if (m_currentKey == "register") {
        ui->sectionTitleLabel->setText(QStringLiteral("Ders Kayıt İşlemleri"));
        ui->contentStack->setCurrentWidget(ui->pageRegistration);
        populateRegistrationSection();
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

void StudentDashboardWidget::populateOverview() {
    const QVariantList cards = m_frame.initDashboardCards();
    QLabel* titles[4] = {ui->card1TitleLabel, ui->card2TitleLabel, ui->card3TitleLabel, ui->card4TitleLabel};
    QLabel* values[4] = {ui->card1ValueLabel, ui->card2ValueLabel, ui->card3ValueLabel, ui->card4ValueLabel};
    for (int i = 0; i < 4 && i < cards.size(); ++i) {
        const QVariantMap m = cards[i].toMap();
        titles[i]->setText(m.value("title").toString());
        values[i]->setText(m.value("value").toString());
    }
}

void StudentDashboardWidget::populateTableSection(const QString& key) {
    using UiHelpers::ColumnSpec;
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
    } else if (key == "advisor") {
        ui->sectionTitleLabel->setText(QStringLiteral("Danışman Bilgisi"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"label", "Bilgi"}, {"value", "Değer"}},
                                     m_frame.viewAdvisorInfo());
    } else if (key == "schedule") {
        ui->sectionTitleLabel->setText(QStringLiteral("Ders Programı"));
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
    } else if (key == "grades") {
        ui->sectionTitleLabel->setText(QStringLiteral("Notlarım"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Ders Kodu"},
                                      {"name", "Ders Adı"},
                                      {"midterm", "Vize"},
                                      {"finalExam", "Final"},
                                      {"average", "Ortalama"},
                                      {"letter", "Durum / Harf"}},
                                     m_frame.viewGrades());
    } else if (key == "gpa") {
        ui->sectionTitleLabel->setText(QStringLiteral("Dönem Ortalaması"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"label", "Bilgi"}, {"value", "Değer"}},
                                     m_frame.viewSemesterGPA());
    } else if (key == "transcript") {
        ui->sectionTitleLabel->setText(QStringLiteral("Transkript"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"term", "Durum"},
                                      {"code", "Ders Kodu"},
                                      {"name", "Ders Adı"},
                                      {"credit", "Kredi"},
                                      {"letter", "Harf"},
                                      {"points", "Katsayı"}},
                                     m_frame.viewTranscript());
    } else if (key == "attendance") {
        ui->sectionTitleLabel->setText(QStringLiteral("Devamsızlık Bilgilerim"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Ders Kodu"},
                                      {"name", "Ders Adı"},
                                      {"absentHours", "Devamsız (Saat)"},
                                      {"totalHours", "Toplam (Saat)"},
                                      {"percent", "Oran"}},
                                     m_frame.viewAttendance());
    }
}

void StudentDashboardWidget::populateRegistrationSection() {
    const bool open = m_simDate.isCourseRegistrationOpen();
    ui->regPeriodBannerLabel->setText(m_frame.registrationStatusText());
    ui->regPeriodBannerLabel->setStyleSheet(
        open ? "background-color: #e8f5e9; color: #2e7d32; border: 1px solid #a5d6a7; "
               "border-radius: 10px; padding: 10px 14px; font-weight: bold; font-size: 13px;"
             : "background-color: #fff8e1; color: #8d6e00; border: 1px solid #ffe082; "
               "border-radius: 10px; padding: 10px 14px; font-weight: bold; font-size: 13px;");

    const QVariantList rows = m_frame.availableCourseRows();
    QTableWidget* table = ui->regCoursesTable;
    table->clear();
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels(
        {"Kod", "Ders Adı", "Kredi", "Öğretim Üyesi", "Durum", "İşlem"});
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(46);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(3, QHeaderView::Stretch);
    header->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(5, QHeaderView::Fixed);
    table->setColumnWidth(5, 120);

    table->setRowCount(rows.size());

    for (int r = 0; r < rows.size(); ++r) {
        const QVariantMap m = rows[r].toMap();
        const QString code = m.value("code").toString();
        table->setItem(r, 0, new QTableWidgetItem(code));
        table->setItem(r, 1, new QTableWidgetItem(m.value("name").toString()));
        table->setItem(r, 2, new QTableWidgetItem(m.value("credit").toString()));
        table->setItem(r, 3, new QTableWidgetItem(m.value("instructor").toString()));
        table->setItem(r, 4, new QTableWidgetItem(m.value("status").toString()));

        auto* cell = new QWidget(table);
        auto* lay = new QHBoxLayout(cell);
        lay->setContentsMargins(8, 4, 8, 4);
        auto* btn = UiHelpers::makeTableButton(QStringLiteral("Kayıt Ol"), "#3974b9", "#2e609b");
        btn->setEnabled(m.value("canRegister").toBool());
        connect(btn, &QPushButton::clicked, this, [this, code]() {
            const QVariantMap res = m_frame.registerCourse(code);
            UiHelpers::setFeedbackLabel(ui->regFeedbackLabel,
                                        res.value("message").toString(),
                                        res.value("ok").toBool());
            QTimer::singleShot(0, this, [this]() { populateRegistrationSection(); });
        });
        lay->addWidget(btn);
        table->setCellWidget(r, 5, cell);
    }
}

void StudentDashboardWidget::populateTodoSection() {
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
        table->setItem(r, 0, new QTableWidgetItem(QString::number(idx+1)));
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
