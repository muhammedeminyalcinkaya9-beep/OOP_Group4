#ifndef UIHELPERS_H
#define UIHELPERS_H

#include <QDialog>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVariantList>
#include <QVariantMap>
#include "SimulationDate.h"
#include "User.h"
#include "ui_SimulationDateDialog.h"

namespace UiHelpers {

struct ColumnSpec {
    QString key;
    QString title;
    int stretch = 1;
};

inline QString displayRoleName(const User& user) {
    const std::string roleName = user.getRoleName();
    if (roleName == "STUDENT")
        return QStringLiteral("Student");
    if (roleName == "ACADEMICIAN")
        return QStringLiteral("Academician");
    return QString::fromStdString(roleName);
}

inline void updatePeriodBadge(QLabel* badge, const SimulationDate& simDate) {
    const bool open = simDate.isCourseRegistrationOpen();
    badge->setText(simDate.activePeriodStatus());
    if (open) {
        badge->setStyleSheet(
            "background-color: #e8f5e9; color: #2e7d32; border: 1px solid #a5d6a7; "
            "border-radius: 14px; padding: 6px 14px; font-size: 13px; font-weight: bold;");
    } else {
        badge->setStyleSheet(
            "background-color: #eef2f7; color: #263b60; border: 1px solid #d0d7e2; "
            "border-radius: 14px; padding: 6px 14px; font-size: 13px; font-weight: bold;");
    }
}

inline void setFeedbackLabel(QLabel* label, const QString& message, bool ok) {
    label->setText(message);
    label->setVisible(!message.isEmpty());
    label->setStyleSheet(ok ? "color: #1f8f4e; font-size: 13px; font-weight: bold;"
                            : "color: #d33b3b; font-size: 13px; font-weight: bold;");
}

inline void openSimulationDateDialog(QWidget* parent, SimulationDate& simDate) {
    QDialog dlg(parent);
    Ui::SimulationDateDialog ui;
    ui.setupUi(&dlg);
    ui.dateEdit->setDate(simDate.currentDate());

    bool resetClicked = false;
    QObject::connect(ui.resetTodayBtn, &QPushButton::clicked, &dlg, [&]() {
        simDate.resetDate();
        resetClicked = true;
        dlg.reject();
    });

    if (dlg.exec() == QDialog::Accepted && !resetClicked) {
        simDate.setCurrentDate(ui.dateEdit->date());
    }
}

inline void populateDataTable(QTableWidget* table,
                              const QList<ColumnSpec>& cols,
                              const QVariantList& rows,
                              const QString& emptyText = QStringLiteral("No records to display.")) {
    table->clear();
    table->setColumnCount(cols.size());

    QStringList headers;
    for (const ColumnSpec& c : cols)
        headers << c.title;
    table->setHorizontalHeaderLabels(headers);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(42);
    table->setShowGrid(false);

    QHeaderView* header = table->horizontalHeader();
    for (int i = 0; i < cols.size(); ++i)
        header->setSectionResizeMode(i, QHeaderView::Stretch);

    if (rows.isEmpty()) {
        table->setRowCount(1);
        auto* emptyItem = new QTableWidgetItem(emptyText);
        emptyItem->setForeground(QColor("#68758a"));
        table->setItem(0, 0, emptyItem);
        if (cols.size() > 1)
            table->setSpan(0, 0, 1, cols.size());
        return;
    }

    table->clearSpans();
    table->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        const QVariantMap map = rows[r].toMap();
        for (int c = 0; c < cols.size(); ++c) {
            auto* item = new QTableWidgetItem(map.value(cols[c].key).toString());
            item->setTextAlignment(Qt::AlignVCenter | Qt::AlignLeft);
            table->setItem(r, c, item);
        }
    }
}

inline QPushButton* makeTableButton(const QString& text,
                                    const QString& bgColor = QStringLiteral("#263b60"),
                                    const QString& hoverColor = QStringLiteral("#1d2e4b")) {
    auto* btn = new QPushButton(text);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(QStringLiteral(
        "QPushButton { background-color: %1; color: white; border: none; border-radius: 6px; "
        "padding: 5px 12px; font-size: 12px; font-weight: bold; }"
        "QPushButton:hover { background-color: %2; }"
        "QPushButton:disabled { background-color: #cfd7e3; color: #7b8798; }")
                           .arg(bgColor, hoverColor));
    return btn;
}

} // namespace UiHelpers

#endif // UIHELPERS_H
