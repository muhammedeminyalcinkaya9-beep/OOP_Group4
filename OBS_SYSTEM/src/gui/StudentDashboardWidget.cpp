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
      m_semesterTabBar(nullptr),
      m_tableTabBar(nullptr),
      m_transcriptBar(nullptr),
      m_exportTranscriptBtn(nullptr),
      m_transcriptFeedbackLabel(nullptr),
      m_currentKey("overview") {


    ui->setupUi(this);
    ui->generalOperationsFrame->hide();
    ui->courseAndSemesterOperationsFrame->hide();
    ui->userOperationsFrame->hide();

    m_semesterTabBar = new QTabBar(this);
    m_semesterTabBar->setExpanding(false);
    m_semesterTabBar->setUsesScrollButtons(true);
    m_semesterTabBar->setDrawBase(false);
    m_semesterTabBar->setStyleSheet(
        "QTabBar::tab {"
        "  background: #e4e9f2; color: #263b60; padding: 7px 12px;"
        "  margin-right: 4px; border-radius: 8px; font-weight: 600; font-size: 12px;"
        "}"
        "QTabBar::tab:selected {"
        "  background: #263b60; color: #ffffff;"
        "}"
        "QTabBar::tab:hover:!selected {"
        "  background: #d0d9e8;"
        "}");

    const QStringList classLabels = {
        QStringLiteral("All"),
        QStringLiteral("1st Year"),
        QStringLiteral("2nd Year"),
        QStringLiteral("3rd Year"),
        QStringLiteral("4th Year")
    };
    for (const QString& label : classLabels)
        m_semesterTabBar->addTab(label);

    m_semesterTabBar->setCurrentIndex(1);
    ui->regPageLayout->insertWidget(2, m_semesterTabBar);
    connect(m_semesterTabBar, &QTabBar::currentChanged, this, [this](int) {
        if (m_currentKey == "register")
            populateRegistrationSection();
    });

    m_tableTabBar = new QTabBar(this);
    m_tableTabBar->setExpanding(false);
    m_tableTabBar->setUsesScrollButtons(true);
    m_tableTabBar->setDrawBase(false);
    m_tableTabBar->setStyleSheet(m_semesterTabBar->styleSheet());
    m_tableTabBar->hide();
    ui->tablePageLayout->insertWidget(0, m_tableTabBar);
    connect(m_tableTabBar, &QTabBar::currentChanged, this, [this](int) {
        if (m_currentKey == "gpa" || m_currentKey == "attendance")
            refreshTableWithTab();
    });

    m_transcriptBar = new QWidget(this);
    auto* trLay = new QHBoxLayout(m_transcriptBar);
    trLay->setContentsMargins(0, 8, 0, 0);
    trLay->setSpacing(12);
    m_exportTranscriptBtn = new QPushButton(QStringLiteral("Save Transcript to Desktop"), m_transcriptBar);
    m_exportTranscriptBtn->setCursor(Qt::PointingHandCursor);
    m_exportTranscriptBtn->setStyleSheet(
        "QPushButton { background-color: #263b60; color: #ffffff; border: none; "
        "border-radius: 8px; padding: 9px 18px; font-weight: 600; font-size: 13px; }"
        "QPushButton:hover { background-color: #1c2d4a; }");
    m_transcriptFeedbackLabel = new QLabel(m_transcriptBar);
    m_transcriptFeedbackLabel->setVisible(false);
    trLay->addWidget(m_exportTranscriptBtn);
    trLay->addWidget(m_transcriptFeedbackLabel, 1);
    m_transcriptBar->hide();
    ui->tablePageLayout->addWidget(m_transcriptBar);
    connect(m_exportTranscriptBtn, &QPushButton::clicked, this, [this]() {
        const QVariantMap res = m_frame.exportTranscriptToDesktop();
        UiHelpers::setFeedbackLabel(m_transcriptFeedbackLabel,
                                    res.value("message").toString(),
                                    res.value("ok").toBool());
    });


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
                                        QStringLiteral("Please fill in all password fields."),
                                        false);
            return;
        }
        if (newP != repP) {
            UiHelpers::setFeedbackLabel(ui->passFeedbackLabel,
                                        QStringLiteral("New passwords do not match."),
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
    if (m_semesterTabBar) {
        m_semesterTabBar->blockSignals(true);
        m_semesterTabBar->setCurrentIndex(1);
        m_semesterTabBar->blockSignals(false);
    }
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
        ui->sectionTitleLabel->setText(QStringLiteral("Overview"));
        ui->contentStack->setCurrentWidget(ui->pageOverview);
        populateOverview();
    } else if (m_currentKey == "register") {
        ui->sectionTitleLabel->setText(QStringLiteral("Course Registration"));
        ui->contentStack->setCurrentWidget(ui->pageRegistration);
        populateRegistrationSection();
    } else if (m_currentKey == "todo") {
        ui->sectionTitleLabel->setText(QStringLiteral("To-Do List"));
        ui->contentStack->setCurrentWidget(ui->pageTodo);
        populateTodoSection();
    } else if (m_currentKey == "password") {
        ui->sectionTitleLabel->setText(QStringLiteral("Change Password"));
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
    configureTableTabBar(key);
    if (key == "general") {
        ui->sectionTitleLabel->setText(QStringLiteral("General Information"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"label", "Info"}, {"value", "Value"}},
                                     m_frame.viewGeneralInfo());
    } else if (key == "calendar") {
        ui->sectionTitleLabel->setText(QStringLiteral("Academic Calendar"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"date", "Date"}, {"title", "Event"}},
                                     m_frame.viewAcademicCalendar());
    } else if (key == "advisor") {
        ui->sectionTitleLabel->setText(QStringLiteral("Advisor Information"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"label", "Info"}, {"value", "Value"}},
                                     m_frame.viewAdvisorInfo());
    } else if (key == "schedule") {
        ui->sectionTitleLabel->setText(QStringLiteral("Course Schedule"));
        const QString emptyMsg = m_simDate.hasSemesterStarted()
                                     ? QStringLiteral("No course schedule available.")
                                     : (QStringLiteral("This service is currently inactive (") +
                                        m_simDate.activePeriodStatus() +
                                        QStringLiteral("). Course schedule will open when classes start on ") +
                                        m_simDate.semesterStartText() +
                                        QStringLiteral("."));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Course Code"},
                                      {"name", "Course Name"},
                                      {"day", "Day"},
                                      {"time", "Time"},
                                      {"room", "Room"}},
                                     m_frame.viewCourseSchedule(),
                                     emptyMsg);
    } else if (key == "exams") {
        ui->sectionTitleLabel->setText(QStringLiteral("Exam Schedule"));
        const QString emptyMsg = m_simDate.hasSemesterStarted()
                                     ? QStringLiteral("No exam schedule announced.")
                                     : (QStringLiteral("Exam schedule service is currently inactive (") +
                                        m_simDate.activePeriodStatus() +
                                        QStringLiteral("). Available after classes start (") +
                                        m_simDate.semesterStartText() +
                                        QStringLiteral(")."));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Course Code"},
                                      {"name", "Course / Type"},
                                      {"examDate", "Exam Date"},
                                      {"room", "Room"}},
                                     m_frame.viewExamSchedule(),
                                     emptyMsg);
    } else if (key == "grades") {
        ui->sectionTitleLabel->setText(QStringLiteral("My Grades"));
        const QString emptyMsg = m_simDate.hasSemesterStarted()
                                     ? QStringLiteral("No enrolled courses or grades for the active term.")
                                     : (QStringLiteral("Grade viewing service is inactive on this date (") +
                                        m_simDate.activePeriodStatus() +
                                        QStringLiteral("). Available when classes start on ") +
                                        m_simDate.semesterStartText() +
                                        QStringLiteral("."));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Course Code"},
                                      {"name", "Course Name"},
                                      {"midterm", "Midterm"},
                                      {"quiz", "Quiz"},
                                      {"lab", "Lab"},
                                      {"homework", "Homework"},
                                      {"project", "Project"},
                                      {"finalExam", "Final"},
                                      {"average", "Average"},
                                      {"letter", "Status / Grade"}},
                                     m_frame.viewGrades(),
                                     emptyMsg);
    } else if (key == "gpa") {
        ui->sectionTitleLabel->setText(QStringLiteral("Semester GPA"));
        refreshTableWithTab();
    } else if (key == "transcript") {
        ui->sectionTitleLabel->setText(QStringLiteral("Transcript"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"term", "Status"},
                                      {"code", "Course Code"},
                                      {"name", "Course Name"},
                                      {"credit", "Credits"},
                                      {"letter", "Grade"},
                                      {"points", "Points"}},
                                     m_frame.viewTranscript());
    } else if (key == "attendance") {
        ui->sectionTitleLabel->setText(QStringLiteral("My Attendance"));
        refreshTableWithTab();
    }
}

void StudentDashboardWidget::configureTableTabBar(const QString& key) {
    if (m_transcriptBar) {
        m_transcriptBar->setVisible(key == "transcript");
        if (m_transcriptFeedbackLabel) {
            m_transcriptFeedbackLabel->clear();
            m_transcriptFeedbackLabel->setVisible(false);
        }
    }

    if (!m_tableTabBar)
        return;

    m_tableTabBar->blockSignals(true);
    while (m_tableTabBar->count() > 0)
        m_tableTabBar->removeTab(0);

    if (key == "gpa") {
        m_tableTabBar->addTab(QStringLiteral("All"));
        for (const QString& term : m_frame.availableGpaTerms())
            m_tableTabBar->addTab(term);
        m_tableTabBar->setCurrentIndex(0);
        m_tableTabBar->show();
    } else if (key == "attendance") {
        const QStringList attTabs = {
            QStringLiteral("Active Term"),
            QStringLiteral("Semester 1"),
            QStringLiteral("Semester 2"),
            QStringLiteral("Semester 3"),
            QStringLiteral("Semester 4"),
            QStringLiteral("Semester 5"),
            QStringLiteral("Semester 6"),
            QStringLiteral("Semester 7"),
            QStringLiteral("Semester 8")
        };
        for (const QString& label : attTabs)
            m_tableTabBar->addTab(label);
        m_tableTabBar->setCurrentIndex(0);
        m_tableTabBar->show();
    } else {
        m_tableTabBar->hide();
    }
    m_tableTabBar->blockSignals(false);
}

void StudentDashboardWidget::refreshTableWithTab() {
    if (m_currentKey == "gpa") {
        const int idx = m_tableTabBar ? m_tableTabBar->currentIndex() : 0;
        const QString filter = (idx > 0 && m_tableTabBar)
                                   ? m_tableTabBar->tabText(idx)
                                   : QStringLiteral("All");
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"label", "Info"}, {"value", "Value"}},
                                     m_frame.viewSemesterGPA(filter));
    } else if (m_currentKey == "attendance") {
        const int idx = m_tableTabBar ? m_tableTabBar->currentIndex() : 0;
        const int semFilter = (idx >= 1 && idx <= 8)
                                  ? idx : 0;
        const QString emptyMsg = m_simDate.hasSemesterStarted()
                                     ? QStringLiteral("No attendance records found for the selected term.")
                                     : (QStringLiteral("Attendance service is inactive during pre-registration / registration (") +
                                        m_simDate.activePeriodStatus() +
                                        QStringLiteral("). Classes start: ") +
                                        m_simDate.semesterStartText());
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Course Code"},
                                      {"name", "Course Name"},
                                      {"absentHours", "Absent (Hours)"},
                                      {"totalHours", "Total (Hours)"},
                                      {"percent", "Rate"}},
                                     m_frame.viewAttendance(semFilter),
                                     emptyMsg);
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

    const int selectedSemester = m_semesterTabBar ? m_semesterTabBar->currentIndex() : 0;
    const QVariantList rows = m_frame.availableCourseRows(selectedSemester);
    QTableWidget* table = ui->regCoursesTable;
    table->clear();
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels(
        {"Code", "Course Name", "Credits", "Quota", "Instructor", "Status", "Action"});
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(46);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(4, QHeaderView::Stretch);
    header->setSectionResizeMode(5, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(6, QHeaderView::Fixed);
    table->setColumnWidth(6, 120);

    table->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        const QVariantMap m = rows[r].toMap();
        const QString code = m.value("code").toString();
        table->setItem(r, 0, new QTableWidgetItem(code));
        table->setItem(r, 1, new QTableWidgetItem(m.value("name").toString()));
        table->setItem(r, 2, new QTableWidgetItem(m.value("credit").toString()));

        auto* quotaItem = new QTableWidgetItem(m.value("quota").toString());
        if (m.value("quotaFull").toBool()) {
            quotaItem->setForeground(QColor("#d33b3b"));
            QFont qf = quotaItem->font();
            qf.setBold(true);
            quotaItem->setFont(qf);
        } else if (m.value("quotaLastSpot").toBool()) {
            quotaItem->setForeground(QColor("#d97706"));
            QFont qf = quotaItem->font();
            qf.setBold(true);
            quotaItem->setFont(qf);
        }
        table->setItem(r, 3, quotaItem);

        table->setItem(r, 4, new QTableWidgetItem(m.value("instructor").toString()));
        table->setItem(r, 5, new QTableWidgetItem(m.value("status").toString()));

        auto* cell = new QWidget(table);
        auto* lay = new QHBoxLayout(cell);
        lay->setContentsMargins(8, 4, 8, 4);
        auto* btn = UiHelpers::makeTableButton(QStringLiteral("Register"), "#3974b9", "#2e609b");
        btn->setEnabled(m.value("canRegister").toBool());
        connect(btn, &QPushButton::clicked, this, [this, code]() {
            const QVariantMap res = m_frame.registerCourse(code);
            UiHelpers::setFeedbackLabel(ui->regFeedbackLabel,
                                        res.value("message").toString(),
                                        res.value("ok").toBool());
            QTimer::singleShot(0, this, [this]() { populateRegistrationSection(); });
        });
        lay->addWidget(btn);
        table->setCellWidget(r, 6, cell);
    }
}

void StudentDashboardWidget::populateTodoSection() {
    const QVariantList rows = m_frame.viewTodoList();
    QTableWidget* table = ui->todoTable;
    table->clear();
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"#", "Task", "Status", "Action"});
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
        auto* empty = new QTableWidgetItem(QStringLiteral("No tasks found."));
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
        table->setItem(r, 0, new QTableWidgetItem(QString::number(idx + 1)));
        table->setItem(r, 1, new QTableWidgetItem(m.value("text").toString()));
        table->setItem(r, 2, new QTableWidgetItem(m.value("status").toString()));

        auto* cell = new QWidget(table);
        auto* lay = new QHBoxLayout(cell);
        lay->setContentsMargins(8, 4, 8, 4);
        auto* delBtn = UiHelpers::makeTableButton(QStringLiteral("Delete"), "#d33b3b", "#b22d2d");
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
