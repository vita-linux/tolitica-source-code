#include "homeCard.h"
#include "dockButton.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QResizeEvent>

// PAGES INSIDE SUB-STACKS (AFTER CLICKING THE BUTTONS)
#include "H_SP_gnrlSettings.h"

HomeCard::HomeCard(QWidget *parent) : QFrame(parent)
{
    setStyleSheet("HomeCard { border: 1px solid #444; border-radius: 12px; }");
    setSizePolicy (QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 30, 30, 30);

    QLabel *header = new QLabel("<h2>Welcome to Tolitica Anti Surveilance Assistant!</h2>", this);
    header->setStyleSheet("font-size: 18px;");
    header->setAlignment(Qt::AlignCenter);

    QLabel *description = new QLabel("With this security application you can also tweak several "
        "configuration from your system, please enjoy.", this);
    description->setStyleSheet("font-size: 14px; color: #888;");
    description->setWordWrap(true);
    description->setAlignment(Qt::AlignCenter);

    QLabel *icon = new QLabel(this);
    QPixmap px(":/icons/resources/icons/logo_y2k.png");
    icon->setPixmap(px.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    icon->setAlignment(Qt::AlignCenter);

    QLabel *optionsLabel = new QLabel("Main options", this);
    optionsLabel->setStyleSheet("font-size: 18px; color: #888;");
    optionsLabel->setAlignment(Qt::AlignCenter);

    m_privacy = new DockButton(QIcon(":/icons/resources/icons/privacy-xray.png"), "Privacy settings", this);
    m_general = new DockButton(QIcon(":/icons/resources/icons/generalSettings.png"), "General settings", this);
    m_theming = new DockButton(QIcon(":/icons/resources/icons/windows-theming.png"), "Windows theming", this);

    QWidget *opsWidget = new QWidget(this);
    m_opsLayout = new QGridLayout(opsWidget);
    m_opsLayout->setSpacing(15);
    m_opsLayout->addWidget(optionsLabel, 0, 0, 1, 3, Qt::AlignCenter);
    m_opsLayout->addWidget(m_privacy, 1, 0, Qt::AlignCenter);
    m_opsLayout->addWidget(m_general, 1, 1, Qt::AlignCenter);
    m_opsLayout->addWidget(m_theming, 1, 2, Qt::AlignCenter);

    layout->addStretch(1);
    layout->addWidget(header);
    layout->addSpacing(8);
    layout->addWidget(description);
    layout->addStretch(1);
    layout->addWidget(icon, 0, Qt::AlignCenter);
    layout->addStretch(1);
    layout->addWidget(opsWidget, 0, Qt::AlignCenter);
    layout->addStretch(1);
}

void HomeCard::resizeEvent(QResizeEvent *event)
{
    QFrame::resizeEvent(event);
    bool compact = event->size().width() < 600;
    if (compact != m_compact) {
        m_compact = compact;
        arrangeButtons(compact);
    }
}

void HomeCard::arrangeButtons(bool compact)
{
    // remove all from layout
    m_opsLayout->removeWidget(m_privacy);
    m_opsLayout->removeWidget(m_general);
    m_opsLayout->removeWidget(m_theming);

    if (compact) {
        // stack vertically
        m_opsLayout->addWidget(m_privacy, 1, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_general, 2, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_theming, 3, 0, Qt::AlignCenter);
    } else {
        // side by side
        m_opsLayout->addWidget(m_privacy, 1, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_general, 1, 1, Qt::AlignCenter);
        m_opsLayout->addWidget(m_theming, 1, 2, Qt::AlignCenter);
    }
}
