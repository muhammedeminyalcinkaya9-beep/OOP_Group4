#include "HomeWidget.h"
#include "ui_HomeScreen.h"

HomeWidget::HomeWidget(AuthFrame& authFrame, QWidget* parent)
    : QWidget(parent),
      ui(new Ui::HomeScreen),
      m_authFrame(authFrame) {
    ui->setupUi(this);

    connect(ui->studentRoleBtn, &QPushButton::clicked, this, [this]() {
        m_authFrame.selectRole("student");
    });
    connect(ui->academicianRoleBtn, &QPushButton::clicked, this, [this]() {
        m_authFrame.selectRole("academician");
    });
}

HomeWidget::~HomeWidget() {
    delete ui;
}
