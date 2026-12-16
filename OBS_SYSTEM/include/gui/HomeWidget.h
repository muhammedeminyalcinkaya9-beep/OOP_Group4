#ifndef HOMEWIDGET_H
#define HOMEWIDGET_H

#include <QWidget>
#include "AuthFrame.h"

namespace Ui {
class HomeScreen;
}

class HomeWidget : public QWidget {
    Q_OBJECT

public:
    explicit HomeWidget(AuthFrame& authFrame, QWidget* parent = nullptr);
    ~HomeWidget() override;

private:
    Ui::HomeScreen* ui;
    AuthFrame& m_authFrame;
};

#endif // HOMEWIDGET_H
