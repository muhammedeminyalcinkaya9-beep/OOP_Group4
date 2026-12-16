#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include "AuthFrame.h"

namespace Ui {
class LoginScreen;
}

class LoginWidget : public QWidget {
    Q_OBJECT

public:
    explicit LoginWidget(AuthFrame& authFrame, QWidget* parent = nullptr);
    ~LoginWidget() override;

    void resetInputs();

private slots:
    void syncFromAuthFrame();
    void submitLogin();

private:
    Ui::LoginScreen* ui;
    AuthFrame& m_authFrame;
};

#endif // LOGINWIDGET_H
