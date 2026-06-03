#pragma once

#include <QPushButton>
#include <QIcon>
#include <QString>

class IconPanel : public QPushButton {
    Q_OBJECT
public:
    explicit IconPanel(const QIcon &icon,
        int iconSize = 28,
        int fixedSize = 48,
        const QString &borderRadius = "8px",
        const QString &bg = "#333",
        const QString &hoverBg = "#444",
        const QString &toolTip = "",
        QWidget *parent = nullptr);
};
