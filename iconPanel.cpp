#include "iconPanel.h"

IconPanel::IconPanel(const QIcon &icon, int iconSize, int fixedSize,
    const QString &borderRadius, const QString &bg,
    const QString &hoverBg, const QString &toolTip,
    QWidget *parent)
        : QPushButton(parent) {

    setIcon(icon);
    setIconSize(QSize(iconSize, iconSize));
    setFixedSize(fixedSize, fixedSize);
    setCursor(Qt::PointingHandCursor);
    setToolTip(toolTip);
    setStyleSheet(QString(
        "QPushButton { background: %1; border-radius: %2; border: none; }"
        "QPushButton:hover { background: %3; }")
        .arg(bg, borderRadius, hoverBg));
}
