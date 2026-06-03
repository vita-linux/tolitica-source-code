#include "toggleSwitch.h"

ToggleSwitch::ToggleSwitch(
    QIcon *icon,
    QString *labelStr,
    bool *isEnabled,
    ToggleCallback actionCallback,
    QObject *parent
)
    : QObject(parent)
    , m_actionCallback(actionCallback) // Initialize the stored callback
{
    m_container = new QWidget();
    if (parent && parent->isWidgetType()) {
        m_container->setParent(qobject_cast<QWidget*>(parent));
    }
    m_layout = new QHBoxLayout(m_container);
    m_layout->setSpacing(10);
    m_layout->setContentsMargins(5, 5, 5, 5);

    m_iconLabel = new QLabel(m_container);
    if (icon) {
        QPixmap iconPixmap = icon->pixmap(32, 32);
        m_iconScaled = new QPixmap(iconPixmap.scaled(32, 32,
            Qt::KeepAspectRatio, Qt::SmoothTransformation));
        m_iconLabel->setPixmap(*m_iconScaled);
    }
    // m_icon = new QLabel(icon);
    // m_iconScaled = m_icon.scaled(60, 60, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    // m_iconLabel->setPixmap(m_iconScaled);

    m_label = new QLabel(m_container);
    if (labelStr) {
        m_label->setText(*labelStr);
    }
    m_label->setStyleSheet("font-size: 14px; color: white;");

    m_toggleSwitch = new QWidget(m_container);
    m_toggleSwitch->setFixedSize(50, 26);

    if (isEnabled && *isEnabled) {
        m_toggleSwitch->setStyleSheet(
            "QWidget { background-color: #4a9eff; border-radius: 13px; }");
    } else {
        m_toggleSwitch->setStyleSheet(
            "QWidget { background-color: #666666; border-radius: 13px; }");
    }

    // Toggle button (circle)
    m_toggleBtn = new QPushButton(m_toggleSwitch);
    m_toggleBtn->setFixedSize(22, 22);
    if (isEnabled && *isEnabled)
    {
        m_toggleBtn->move(26, 2);
    } else {
        m_toggleBtn->move(2, 2);
    }

    m_toggleBtn->setStyleSheet(
        "QPushButton { background-color: white; border-radius: 11px; border: none; }");

    // Update label text based on state
    if (labelStr) {
        m_label->setText(
            (isEnabled && *isEnabled) ? QString("Disable %1").arg(*labelStr)
                                      : QString("Enable %1").arg(*labelStr)
        );
    }

    // Animation for the toggle button movement
    m_toggleAnim = new QPropertyAnimation(m_toggleBtn, "pos");
    m_toggleAnim->setDuration(200);
    m_toggleAnim->setEasingCurve(QEasingCurve::InOutQuad);

    // Animation for bounce effect
    m_widgetToggleAnim = new QPropertyAnimation(m_toggleBtn, "geometry");
    m_widgetToggleAnim->setDuration(150);
    m_widgetToggleAnim->setEasingCurve(QEasingCurve::OutBack);

    // Bounce effect on press
    connect(m_toggleBtn, &QPushButton::pressed, [=]() {
        QRect currentGeo = m_toggleBtn->geometry();
        m_widgetToggleAnim->setStartValue(currentGeo);
        QRect newGeo = currentGeo.adjusted(-2, -2, -2, -2);
        m_widgetToggleAnim->setEndValue(newGeo);
        m_widgetToggleAnim->start();
    });
    connect(m_toggleBtn, &QPushButton::released, [=]() {
        QRect currentGeo = m_toggleBtn->geometry();
        m_widgetToggleAnim->setStartValue(currentGeo);
        QRect newGeo = currentGeo.adjusted(2, 2, -2, -2);
        m_widgetToggleAnim->setEndValue(newGeo);
        m_widgetToggleAnim->start();
    });

    // Toggle effect on click
    connect(m_toggleBtn, &QPushButton::clicked, this, [=]() mutable {
        if (!isEnabled || !m_actionCallback) return;

        // Temporary QCheckBox that mimics the toggle state
        QCheckBox *tempCheckBox = new QCheckBox();
        tempCheckBox->setChecked(!(*isEnabled)); // Toggle the current state

        // Call the dynamic callback instead of hardcoding classes
        m_actionCallback(this, tempCheckBox, [=](bool success) mutable {
            if (success) {
                *isEnabled = tempCheckBox->isChecked();

                if (*isEnabled) {
                    m_toggleAnim->setStartValue(m_toggleBtn->pos());
                    m_toggleAnim->setEndValue(QPoint(26, 2));
                    m_toggleSwitch->setStyleSheet(
                        "QWidget { background-color: #4a9eff; border-radius: 13px; }");
                } else {
                    m_toggleAnim->setStartValue(m_toggleBtn->pos());
                    m_toggleAnim->setEndValue(QPoint(2, 2));
                    m_toggleSwitch->setStyleSheet(
                        "QWidget { background-color: #666666; border-radius: 13px; }");
                }

                if (labelStr) {
                    m_label->setText(
                        *isEnabled ? QString("Disable %1").arg(*labelStr)
                                   : QString("Enable %1").arg(*labelStr)
                        );
                }
                m_toggleAnim->start();
            }

            tempCheckBox->deleteLater();
        });
    });

    // Add widgets to layout
    if (icon) {
        m_layout->addWidget(m_iconLabel);
    }
    m_layout->addWidget(m_label);
    m_layout->addStretch();
    m_layout->addWidget(m_toggleSwitch);
}
