#pragma once

#include <QWidget>
#include <QPropertyAnimation>
#include <QIcon>
#include <QPushButton>

class gnrlBtn : public QWidget
{
    Q_OBJECT

public:
    explicit gnrlBtn(const QIcon &icon, int baseSize = 48, QWidget *parent = nullptr);

signals:
    void clicked();

protected:
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    QPropertyAnimation *m_anim;
    QPushButton *m_btn;
    int m_baseSize;
};
