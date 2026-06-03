#pragma once

#include <QPushButton>
#include <QIcon>
#include <QSize>

class IconButton : public QPushButton
{
    Q_OBJECT
public:
    explicit IconButton(const QIcon &icon, int size = 36, QWidget *parent = nullptr);
};
