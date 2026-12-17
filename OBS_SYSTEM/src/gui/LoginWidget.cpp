#include "LoginWidget.h"
#include <QIntValidator>
#include "ui_LoginScreen.h"

LoginWidget::LoginWidget(AuthFrame& authFrame, QWidget* parent)
    : QWidget(parent),
      ui(new Ui::LoginScreen),
      m_authFrame(authFrame) {
    ui->setupUi(this);

    ui->captchaLineEdit->setValidator(new QIntValidator(0, 99999, this));

    connect(&m_authFrame, &AuthFrame::selectedRoleChanged, this, &LoginWidget::syncFromAuthFrame);
    connect(&m_authFrame, &AuthFrame::errorMessageChanged, this, &LoginWidget::syncFromAuthFrame);
    connect(&m_authFrame, &AuthFrame::captchaCodeChanged, this, [this]() {
        ui->captchaCodeLabel->setText(QString::number(m_authFrame.captchaCode()));
        ui->captchaLineEdit->clear();
    });

    connect(ui->refreshCaptchaBtn, &QPushButton::clicked, &m_authFrame, &AuthFrame::refreshCaptcha);
    connect(ui->loginBtn, &QPushButton::clicked, this, &LoginWidget::submitLogin);
    connect(ui->passwordLineEdit, &QLineEdit::returnPressed, this, &LoginWidget::submitLogin);
    connect(ui->captchaLineEdit, &QLineEdit::returnPressed, this, &LoginWidget::submitLogin);
    connect(ui->backBtn, &QPushButton::clicked, &m_authFrame, &AuthFrame::goBack);

    syncFromAuthFrame();
}

LoginWidget::~LoginWidget() {
    delete ui;
}

void LoginWidget::resetInputs() {
    ui->idLineEdit->clear();
    ui->passwordLineEdit->clear();
    ui->captchaLineEdit->clear();
    syncFromAuthFrame();
}

void LoginWidget::syncFromAuthFrame() {
    const bool isStudent = (m_authFrame.selectedRole() != "academician");
    ui->loginTitleLabel->setText(isStudent ? QStringLiteral("ÖĞRENCİ GİRİŞİ")
                                           : QStringLiteral("AKADEMİSYEN GİRİŞİ"));
    ui->idLineEdit->setPlaceholderText(isStudent ? QStringLiteral("Öğrenci numarası")
                                                 : QStringLiteral("Sicil numarası"));
    ui->captchaCodeLabel->setText(QString::number(m_authFrame.captchaCode()));
    const QString error = m_authFrame.errorMessage();
    ui->errorLabel->setText(error);

    if (error == "Numara veya şifre hatalı." ||
        error == "Sicil no veya şifre hatalı.") {
        ui->idLineEdit->clear();
        ui->passwordLineEdit->clear();
    }
}

void LoginWidget::submitLogin() {
    const int code = ui->captchaLineEdit->text().trimmed().toInt();
    m_authFrame.onLoginButtonClick(ui->idLineEdit->text(), ui->passwordLineEdit->text(), code);
}
