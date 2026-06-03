#pragma once

#include <QWidget>
#include <QPropertyAnimation>
#include <QIcon>

class DockButton : public QWidget
{
    Q_OBJECT
public:
    explicit DockButton(const QIcon &icon, const QString &label, QWidget *parent = nullptr);

signals:
    void clicked();

protected:
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    QPropertyAnimation *m_anim;
    QPoint m_basePos;
};
