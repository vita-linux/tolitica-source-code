#include "iconbutton.h"

IconButton::IconButton(const QIcon &icon, int size, QWidget *parent)
    : QPushButton(parent)
{
    setIcon(icon);
    setIconSize(QSize(size - 12, size - 12));
    setFixedSize(size, size);
    setCursor(Qt::PointingHandCursor);
    setStyleSheet("QPushButton { background: transparent; border: none; }");
}
