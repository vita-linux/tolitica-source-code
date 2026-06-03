#pragma once
#include <QObject>
#include <QPropertyAnimation>
#include <QPushButton>

class panelAnim : public QObject {
    Q_OBJECT

public:
    explicit panelAnim(QWidget *panel, QPushButton *toggleBtn, int duration = 200,
        int openWidth = 130, QObject *parent = nullptr);
private:
    QPropertyAnimation *m_anim;
};
