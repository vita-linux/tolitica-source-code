#include "panelAnim.h"
#include <QIcon>

panelAnim::panelAnim(QWidget *panel, QPushButton *toggleBtn, int duration, int openWidth,
    QObject *parent)
    : QObject(parent)
{
    m_anim = new QPropertyAnimation(panel, "maximumWidth", this);
    m_anim->setDuration(duration);
    m_anim->setEasingCurve(QEasingCurve::InOutQuad);

    connect(toggleBtn, &QPushButton::clicked, this, [=]() {
        const bool opening = (panel->maximumWidth() == 0);
        toggleBtn->setIcon(QIcon(opening
            ? ":/frontend-mechanics/resources/frontend-mechanics/sidebar-close.png"
            : ":/frontend-mechanics/resources/frontend-mechanics/sidebar-open.png"));
        m_anim->setStartValue(panel->maximumWidth());
        m_anim->setEndValue(opening ? openWidth : 0);
        m_anim->start();
    });
}
