#include "hardenCard.h"
#include "dockButton.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QResizeEvent>

HardenCard::HardenCard(QWidget *parent) : QFrame(parent)
{
    setStyleSheet("HardenCard { border: 1px solid #444; border-radius: 12px; }");
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 30, 30, 30);

    QLabel *optionsLabel = new QLabel("Harden browsers", this);
    optionsLabel->setStyleSheet("font-size: 18px;");
    optionsLabel->setAlignment(Qt::AlignCenter);

    QLabel *description = new QLabel(
        "With this options present here, you can harden any of your browsers, to make them "
        "more private and secured"
    );
    description->setStyleSheet("font-size: 14px; color: #888;");
    description->setWordWrap(true);
    description->setAlignment(Qt::AlignCenter);

    m_vivaldi = new DockButton(QIcon(":/icons/resources/icons/vivaldi_128.png"),
        "Harden Vivaldi", this);
    m_firefox = new DockButton(QIcon(":/icons/resources/icons/firefox_128.png"),
        "Harden Firefox", this);
    m_brave = new DockButton(QIcon(":/icons/resources/icons/brave.png"),
        "Harden Brave", this);
    m_floorp = new DockButton(QIcon(":/icons/resources/icons/floorp.png"),
        "Harden Floorp", this);
    m_zenBrowser = new DockButton(QIcon(":/icons/resources/icons/zen.png"),
        "Harden Zen Browser", this);

    QWidget *opsWidget = new QWidget(this);
    m_opsLayout = new QGridLayout(opsWidget);
    m_opsLayout->setSpacing(15);

    layout->addStretch(1);
    layout->addWidget(optionsLabel);
    layout->addWidget(description);
    layout->addSpacing(8);
    layout->addWidget(opsWidget, 0, Qt::AlignCenter);
    layout->addStretch(1);

    arrangeButtons(false);
}

void HardenCard::resizeEvent(QResizeEvent *event)
{
    QFrame::resizeEvent(event);
    bool compact = event->size().width() < 600;
    if (compact != m_compact) {
        m_compact = compact;
        arrangeButtons(compact);
    }
}

void HardenCard::arrangeButtons(bool compact)
{
    m_compact = compact;
    m_opsLayout->removeWidget(m_vivaldi);
    m_opsLayout->removeWidget(m_firefox);
    m_opsLayout->removeWidget(m_brave);
    m_opsLayout->removeWidget(m_floorp);
    m_opsLayout->removeWidget(m_zenBrowser);

    if (compact) {
        m_opsLayout->addWidget(m_vivaldi,    0, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_firefox,    1, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_brave,      2, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_floorp,     3, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_zenBrowser, 4, 0, Qt::AlignCenter);
    } else {
        m_opsLayout->addWidget(m_vivaldi,    0, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_firefox,    0, 1, Qt::AlignCenter);
        m_opsLayout->addWidget(m_brave,      0, 2, Qt::AlignCenter);
        m_opsLayout->addWidget(m_floorp,     0, 3, Qt::AlignCenter);
        m_opsLayout->addWidget(m_zenBrowser, 0, 4, Qt::AlignCenter);
    }
}
