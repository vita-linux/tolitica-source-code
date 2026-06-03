#include "dockButton.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QEnterEvent>
#include <QPushButton>
#include <QMouseEvent>

DockButton::DockButton(const QIcon &icon, const QString &label, QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    QPushButton *btn = new QPushButton(this);
    btn->setIcon(icon);
    btn->setIconSize(QSize(60, 60));
    btn->setFixedSize(100, 100);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet("QPushButton { background: transparent; border: none; }");
    connect(btn, &QPushButton::clicked, this, &DockButton::clicked);

    QLabel *lbl = new QLabel(label, this);
    lbl->setStyleSheet("font-size: 10px; padding-top: 0px; margin-top: 0px;");
    lbl->setFixedHeight(30);
    lbl->setWordWrap(true);
    lbl->setAlignment(Qt::AlignHCenter | Qt::AlignTop);

    layout->addWidget(btn);
    layout->addWidget(lbl);

    m_anim = new QPropertyAnimation(this, "pos", this);
    m_anim->setDuration(150);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
}

void DockButton::enterEvent(QEnterEvent *event)
{
    m_basePos = pos();
    m_anim->stop();
    m_anim->setStartValue(pos());
    m_anim->setEndValue(m_basePos - QPoint(0, 8));
    m_anim->start();
    QWidget::enterEvent(event);
}

void DockButton::leaveEvent(QEvent *event)
{
    m_anim->stop();
    m_anim->setStartValue(pos());
    m_anim->setEndValue(m_basePos);
    m_anim->start();
    QWidget::leaveEvent(event);
}

void DockButton::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton)
        emit clicked();
    QWidget::mousePressEvent(event);
}
