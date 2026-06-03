#pragma once

#include <QMainWindow>

// FOR MEMBER VARIABLES
#include "homeCard.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QMainWindow
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    Ui::Widget *ui;
    QWidget* createEditorPage();

    // **** ERASE-THIS-DEPRECATED **** //
    // .. FOR MEMBER VARIABLES
        /* .. External class member variables (exMV_) */
    // HomeCard *exMV_homeCard;
};
