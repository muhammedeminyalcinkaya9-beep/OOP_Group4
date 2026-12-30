#include "AcademicianDashboardWidget.h"
#include "CourseGradingConfig.h"
#include <QHBoxLayout>
#include <QIntValidator>
#include <QTimer>
#include "UiHelpers.h"
#include "ui_AcademicianDashboard.h"
#include <QMessageBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QSpinBox>

namespace {
class StrictScoreValidator : public QIntValidator {
public:
    using QIntValidator::QIntValidator;

    State validate(QString& input, int& pos) const override {
        if (input.isEmpty())
            return Acceptable;
        const State st = QIntValidator::validate(input, pos);
        if (st == Invalid)
            return Invalid;
        bool ok = false;
        const int val = input.toInt(&ok);
        if (ok && val > top())
            return Invalid;
        return st;
    }
};
}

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

    m_boundariesBtn = UiHelpers::makeTableButton(QStringLiteral("Grade Boundaries"));
    m_finalizeBtn = UiHelpers::makeTableButton(QStringLiteral("Finalize Course Grades"), "#1f8f4e", "#18733e");
    ui->gradeCourseRow->addWidget(m_boundariesBtn);
    ui->gradeCourseRow->addWidget(m_finalizeBtn);
    connect(m_boundariesBtn, &QPushButton::clicked, this, &AcademicianDashboardWidget::editGradeBoundaries);
    connect(m_finalizeBtn, &QPushButton::clicked, this, &AcademicianDashboardWidget::finalizeGrades);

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
        ui->sectionTitleLabel->setText(QStringLiteral("Overview"));
        ui->contentStack->setCurrentWidget(ui->pageOverview);
        populateOverview();
    } else if (m_currentKey == "approvals") {
        ui->sectionTitleLabel->setText(QStringLiteral("Registration Approvals"));
        ui->contentStack->setCurrentWidget(ui->pageApprovals);
        populateApprovalsSection();
    } else if (m_currentKey == "grades") {
        ui->sectionTitleLabel->setText(QStringLiteral("Grade Entry"));
        ui->contentStack->setCurrentWidget(ui->pageGrades);
        reloadGradeCoursesAndRoster();
    } else if (m_currentKey == "attendance") {
        ui->sectionTitleLabel->setText(QStringLiteral("Attendance Management"));
        ui->contentStack->setCurrentWidget(ui->pageAttendance);
        reloadAttendanceCoursesAndRoster();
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
        ui->sectionTitleLabel->setText(QStringLiteral("General Information"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"label", "Info"}, {"value", "Value"}},
                                     m_frame.viewGeneralInfo());
    } else if (key == "calendar") {
        ui->sectionTitleLabel->setText(QStringLiteral("Academic Calendar"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"date", "Date"}, {"title", "Event"}},
                                     m_frame.viewAcademicCalendar());
    } else if (key == "schedule") {
        ui->sectionTitleLabel->setText(QStringLiteral("My Course Schedule"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"code", "Course Code"},
                                      {"name", "Course Name"},
                                      {"day", "Day"},
                                      {"time", "Time"},
                                      {"room", "Room"}},
                                     m_frame.viewCourseSchedule());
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
    } else if (key == "advisees") {
        ui->sectionTitleLabel->setText(QStringLiteral("My Advisees"));
        UiHelpers::populateDataTable(ui->dataTableWidget,
                                     {{"studentNo", "Student ID"},
                                      {"name", "Full Name"},
                                      {"faculty", "Department"}},
                                     m_frame.viewAdvisees(),
                                     QStringLiteral("You have no assigned advisees."));
    }
}

void AcademicianDashboardWidget::populateApprovalsSection() {
    const bool approvalOpen = m_simDate.isRegistrationApprovalOpen();
    if (!approvalOpen) {
        UiHelpers::setFeedbackLabel(
            ui->approvalFeedbackLabel,
            QStringLiteral("Registration approval is currently closed (Active window: ") +
                m_simDate.approvalPeriodText() +
                QStringLiteral("). Move Simulation Date into the registration period."),
            false);
    } else if (ui->approvalFeedbackLabel->text().startsWith(
                   QStringLiteral("Registration approval is currently closed"))) {
        ui->approvalFeedbackLabel->clear();
        ui->approvalFeedbackLabel->setVisible(false);
    }

    const QVariantList rows = m_frame.viewPendingRegistrations();
    QTableWidget* table = ui->approvalsTable;
    table->clear();
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels(
        {"Student ID", "Full Name", "Course", "Credits", "Prerequisite Status", "Action"});
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(48);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(2, QHeaderView::Stretch);
    header->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(5, QHeaderView::Fixed);
    table->setColumnWidth(5, 195);

    if (rows.isEmpty()) {
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(QStringLiteral("No pending course registrations."));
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
        const QString code = m.value("courseCode").toString();
        table->setItem(r, 0, new QTableWidgetItem(stuNo));
        table->setItem(r, 1, new QTableWidgetItem(m.value("name").toString()));
        table->setItem(r, 2, new QTableWidgetItem(code + " - " + m.value("courseName").toString()));
        table->setItem(r, 3, new QTableWidgetItem(m.value("credit").toString()));

        auto* prereqItem = new QTableWidgetItem(m.value("prerequisiteText").toString());
        const bool prereqMet = m.value("prerequisiteMet").toBool();
        prereqItem->setForeground(QColor(prereqMet ? "#1f8f4e" : "#d33b3b"));
        QFont f = prereqItem->font();
        f.setBold(!prereqMet);
        prereqItem->setFont(f);
        table->setItem(r, 4, prereqItem);

        auto* cell = new QWidget(table);
        auto* lay = new QHBoxLayout(cell);
        lay->setContentsMargins(6, 4, 6, 4);
        lay->setSpacing(6);
        auto* okBtn = UiHelpers::makeTableButton(QStringLiteral("Approve"), "#1f8f4e", "#18733e");
        auto* rejBtn = UiHelpers::makeTableButton(QStringLiteral("Reject"), "#d33b3b", "#b22d2d");
        okBtn->setEnabled(approvalOpen);
        rejBtn->setEnabled(approvalOpen);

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
        table->setCellWidget(r, 5, cell);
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
    const bool semesterStarted = m_simDate.hasSemesterStarted();
    const bool midOpen = m_simDate.isMidtermPeriodStarted();
    const bool finOpen = m_simDate.isFinalPeriodStarted();
    const QString courseCode = ui->gradeCourseCombo->currentData().toString();

    QTableWidget* table = ui->gradesTable;
    table->clear();
    table->setColumnCount(10);
    table->setHorizontalHeaderLabels(
{"Student ID", "Full Name", "Midterm", "Quiz", "Lab", "Homework", "Project", "Final", "Avg. / Grade", "Action"});
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(50);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    for (int col = 2; col <= 7; ++col) {
        header->setSectionResizeMode(col, QHeaderView::Fixed);
        table->setColumnWidth(col, 66);
    }
    header->setSectionResizeMode(8, QHeaderView::Fixed);
    table->setColumnWidth(8, 96);
    header->setSectionResizeMode(9, QHeaderView::Fixed);
    table->setColumnWidth(9, 90);
    m_boundariesBtn->setEnabled(semesterStarted && !courseCode.isEmpty());
    m_finalizeBtn->setEnabled(false);
    if (!semesterStarted) {
        ui->gradeCourseCombo->setEnabled(false);
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(
            QStringLiteral("Grade entry service is inactive on this date (") +
            m_simDate.activePeriodStatus() +
            QStringLiteral("). Available when classes start on ") +
            m_simDate.semesterStartText() +
            QStringLiteral("."));
        empty->setForeground(QColor("#8d6e00"));
        table->setItem(0, 0, empty);
        table->setSpan(0, 0, 1, 10);
        return;
    }

    ui->gradeCourseCombo->setEnabled(true);
    if (!courseCode.isEmpty()) {
        UiHelpers::setFeedbackLabel(
            ui->gradeFeedbackLabel,
            QStringLiteral("Grading Weights: ") + CourseGradingConfig::componentSummary(courseCode),
            true);
    }

    const QVariantList rows = m_frame.viewCourseRoster(courseCode);

    if (rows.isEmpty()) {
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(QStringLiteral("No active students enrolled in this course."));
        empty->setForeground(QColor("#68758a"));
        table->setItem(0, 0, empty);
        table->setSpan(0, 0, 1, 10);
        return;
    }

    const bool hasMid = CourseGradingConfig::hasComponent(courseCode, QStringLiteral("midterm"));
    const bool hasQuiz = CourseGradingConfig::hasComponent(courseCode, QStringLiteral("quiz"));
    const bool hasLab = CourseGradingConfig::hasComponent(courseCode, QStringLiteral("lab"));
    const bool hasHw = CourseGradingConfig::hasComponent(courseCode, QStringLiteral("homework"));
    const bool hasProj = CourseGradingConfig::hasComponent(courseCode, QStringLiteral("project"));
    const bool hasFin = CourseGradingConfig::hasComponent(courseCode, QStringLiteral("final"));

    auto makeScoreCell = [&](int row, int col, const QString& value, bool hasComp, bool periodOpen) -> QLineEdit* {
        auto* edit = new QLineEdit(table);
        edit->setValidator(new StrictScoreValidator(0, 100, edit));
        if (!hasComp) {
            edit->setEnabled(false);
        } else if (!periodOpen) {
            edit->setPlaceholderText(QStringLiteral("Closed"));
            edit->setEnabled(false);
        } else {
            edit->setText(value);
            edit->setPlaceholderText(QStringLiteral("0-100"));
        }
        auto* wrap = new QWidget(table);
        auto* lay = new QHBoxLayout(wrap);
        lay->setContentsMargins(4, 6, 4, 6);
        lay->addWidget(edit);
        table->setCellWidget(row, col, wrap);
        return edit;
    };
    bool allGraded = true;
    for (const QVariant& item : rows) {
        if (item.toMap().value("average").toString() == "-")
            allGraded = false;
    }
    m_finalizeBtn->setEnabled(finOpen && allGraded);
    table->clearSpans();
    table->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        const QVariantMap m = rows[r].toMap();
        const QString stuNo = m.value("studentNo").toString();
        table->setItem(r, 0, new QTableWidgetItem(stuNo));
        table->setItem(r, 1, new QTableWidgetItem(m.value("name").toString()));

        QLineEdit* midEdit = makeScoreCell(r, 2, m.value("midterm").toString(), hasMid, midOpen);
        QLineEdit* quizEdit = makeScoreCell(r, 3, m.value("quiz").toString(), hasQuiz, semesterStarted);
        QLineEdit* labEdit = makeScoreCell(r, 4, m.value("lab").toString(), hasLab, semesterStarted);
        QLineEdit* hwEdit = makeScoreCell(r, 5, m.value("homework").toString(), hasHw, semesterStarted);
        QLineEdit* projEdit = makeScoreCell(r, 6, m.value("project").toString(), hasProj, semesterStarted);
        QLineEdit* finEdit = makeScoreCell(r, 7, m.value("finalExam").toString(), hasFin, finOpen);

        const QString avgLetter = finOpen
                                      ? (m.value("average").toString() + " / " + m.value("letter").toString())
                                      : QStringLiteral("- / IP");
        table->setItem(r, 8, new QTableWidgetItem(avgLetter));

        auto* btnWrap = new QWidget(table);
        auto* btnLay = new QHBoxLayout(btnWrap);
        btnLay->setContentsMargins(4, 6, 4, 6);
        auto* saveBtn = UiHelpers::makeTableButton(QStringLiteral("Save"));
        connect(saveBtn, &QPushButton::clicked, this,
                [this, stuNo, courseCode, hasMid, hasQuiz, hasLab, hasHw, hasProj, hasFin,
                 midOpen, finOpen, semesterStarted,
                 midEdit, quizEdit, labEdit, hwEdit, projEdit, finEdit]() {
            QVariantMap scores;
            if (hasMid && midOpen && !midEdit->text().trimmed().isEmpty())
                scores["midterm"] = midEdit->text().toDouble();
            if (hasQuiz && semesterStarted && !quizEdit->text().trimmed().isEmpty())
                scores["quiz"] = quizEdit->text().toDouble();
            if (hasLab && semesterStarted && !labEdit->text().trimmed().isEmpty())
                scores["lab"] = labEdit->text().toDouble();
            if (hasHw && semesterStarted && !hwEdit->text().trimmed().isEmpty())
                scores["homework"] = hwEdit->text().toDouble();
            if (hasProj && semesterStarted && !projEdit->text().trimmed().isEmpty())
                scores["project"] = projEdit->text().toDouble();
            if (hasFin && finOpen && !finEdit->text().trimmed().isEmpty())
                scores["final"] = finEdit->text().toDouble();

            const QVariantMap res = m_frame.enterGrades(stuNo, courseCode, scores);
            const bool ok = res.value("ok").toBool();
            UiHelpers::setFeedbackLabel(ui->gradeFeedbackLabel, res.value("message").toString(), ok);
            if (ok)
                QTimer::singleShot(0, this, [this]() { populateGradesRoster(); });
        });
        btnLay->addWidget(saveBtn);
        table->setCellWidget(r, 9, btnWrap);
    }
}
void AcademicianDashboardWidget::editGradeBoundaries() {
    const QString courseCode = ui->gradeCourseCombo->currentData().toString();
    if (courseCode.isEmpty())
        return;

    QDialog dlg(this);
    dlg.setWindowTitle(courseCode + QStringLiteral(" - Grade Boundaries"));
    auto* form = new QFormLayout(&dlg);
    const QStringList letters = {"AA", "BA", "BB", "CB", "CC", "DC", "DD", "FD"};
    const QList<int> current = m_frame.gradeBoundaries(courseCode);
    QList<QSpinBox*> boxes;
    for (int i = 0; i < letters.size(); ++i) {
        auto* box = new QSpinBox(&dlg);
        box->setRange(0, 100);
        box->setValue(current[i]);
        form->addRow(letters[i] + QStringLiteral(" (minimum)"), box);
        boxes.append(box);
    }
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dlg);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    if (dlg.exec() != QDialog::Accepted)
        return;

    QList<int> limits;
    for (QSpinBox* box : boxes)
        limits.append(box->value());
    const QVariantMap res = m_frame.setGradeBoundaries(courseCode, limits);
    populateGradesRoster();
    UiHelpers::setFeedbackLabel(ui->gradeFeedbackLabel, res.value("message").toString(),
                                res.value("ok").toBool());
}

void AcademicianDashboardWidget::finalizeGrades() {
    const QString courseCode = ui->gradeCourseCombo->currentData().toString();
    const auto answer = QMessageBox::question(
        this, QStringLiteral("Finalize Course Grades"),
        QStringLiteral("Finalize letter grades for all students in %1? This cannot be undone.")
            .arg(courseCode));
    if (answer != QMessageBox::Yes)
        return;

    const QVariantMap res = m_frame.finalizeCourseGrades(courseCode);
    populateGradesRoster();
    UiHelpers::setFeedbackLabel(ui->gradeFeedbackLabel, res.value("message").toString(),
                                res.value("ok").toBool());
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
    const bool semesterActive = m_simDate.isSemesterActive();

    QTableWidget* table = ui->attendanceTable;
    table->clear();
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"Student ID", "Full Name", "Absences", "Hours (+/-)", "Action"});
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

    if (!semesterActive) {
        ui->attCourseCombo->setEnabled(false);
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(
            QStringLiteral("Attendance management is currently closed (") +
            m_simDate.activePeriodStatus() +
            QStringLiteral("). Available after classes start (") +
            m_simDate.semesterStartText() +
            QStringLiteral(")."));
        empty->setForeground(QColor("#8d6e00"));
        table->setItem(0, 0, empty);
        table->setSpan(0, 0, 1, 5);
        return;
    }

    ui->attCourseCombo->setEnabled(true);
    const QString courseCode = ui->attCourseCombo->currentData().toString();
    const QVariantList rows = m_frame.viewCourseRoster(courseCode);

    if (rows.isEmpty()) {
        table->setRowCount(1);
        auto* empty = new QTableWidgetItem(QStringLiteral("No active students enrolled in this course."));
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
                                 m.value("totalHours").toString() + " hrs"));

        auto* hoursEdit = new QLineEdit(table);
        hoursEdit->setPlaceholderText("+/- hrs");
        hoursEdit->setValidator(new QIntValidator(-42, 42, hoursEdit));
        auto* hWrap = new QWidget(table);
        auto* hLay = new QHBoxLayout(hWrap);
        hLay->setContentsMargins(6, 6, 6, 6);
        hLay->addWidget(hoursEdit);
        table->setCellWidget(r, 3, hWrap);

        auto* btnWrap = new QWidget(table);
        auto* btnLay = new QHBoxLayout(btnWrap);
        btnLay->setContentsMargins(6, 6, 6, 6);
        auto* addBtn = UiHelpers::makeTableButton(QStringLiteral("Update"), "#3974b9", "#2e609b");
        connect(addBtn, &QPushButton::clicked, this, [this, stuNo, courseCode, hoursEdit]() {
            bool okNum = false;
            const int h = hoursEdit->text().trimmed().toInt(&okNum);
            if (!okNum) {
                UiHelpers::setFeedbackLabel(
                    ui->attFeedbackLabel,
                    QStringLiteral("Please enter a valid number of hours (e.g. 2 or -2)."),
                    false);
                return;
            }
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
