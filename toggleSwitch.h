#pragma once
#include <QHBoxLayout>
#include <QPixmap>
#include <QPushButton>
#include <QPropertyAnimation>
#include <QCheckBox>
#include <QLabel>
#include <functional> // Required for std::fucntion

class ToggleSwitch : public QObject {
    Q_OBJECT

public:
    // Define a clean type name for the function wrapper
    using ToggleCallback = std::function<void(
        QObject*,
        QCheckBox*,
        std::function<void(bool)>)>;

    explicit ToggleSwitch(
        QIcon *icon,
        QString *labelStr,
        bool *isEnabled,
        ToggleCallback actionCallback,
        QObject *parent = nullptr
    );

    // Getter for the container widget
    QWidget* container() const { return m_container; }

private:
    QWidget *m_container;
    QHBoxLayout *m_layout;
    QPixmap *m_icon;
    QLabel *m_iconLabel;
    QPixmap *m_iconScaled;
    QLabel *m_label;
    QWidget *m_toggleSwitch;
    QPushButton *m_toggleBtn;
    QPropertyAnimation *m_toggleAnim;
    QPropertyAnimation *m_widgetToggleAnim;

    ToggleCallback m_actionCallback;
};
