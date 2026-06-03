#include "gnrlBtn.h"
#include <QVBoxLayout>
#include <QEnterEvent>
#include <QPushButton>

gnrlBtn::gnrlBtn(const QIcon &icon, int baseSize, QWidget *parent)
    : QWidget(parent), m_baseSize(baseSize)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_btn = new QPushButton(this);
    m_btn->setIcon(icon);
    m_btn->setIconSize(QSize(m_baseSize, m_baseSize));
    m_btn->setFixedSize(m_baseSize + 12, m_baseSize + 12);
    m_btn->setCursor(Qt::PointingHandCursor);
    m_btn->setStyleSheet("QPushButton { background: transparent; border: none; }");
    connect(m_btn, &QPushButton::clicked, this, &gnrlBtn::clicked);

    layout->addWidget(m_btn);

    m_anim = new QPropertyAnimation(m_btn, "iconSize", this);
    m_anim->setDuration(150);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
}

void gnrlBtn::enterEvent(QEnterEvent *event)
{
    m_anim->stop();
    m_anim->setStartValue(QSize(m_baseSize, m_baseSize));
    m_anim->setEndValue(QSize(m_baseSize + 10, m_baseSize + 10));
    m_anim->start();
    QWidget::enterEvent(event);
}

void gnrlBtn::leaveEvent(QEvent *event)
{
    m_anim->stop();
    m_anim->setStartValue(m_btn->iconSize());
    m_anim->setEndValue(QSize(m_baseSize, m_baseSize));
    m_anim->start();
    QWidget::leaveEvent(event);
}
