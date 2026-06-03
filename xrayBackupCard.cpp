#include "xrayBackupCard.h"
#include "dockButton.h"
#include "gnrlBtn.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QResizeEvent>

xrayBackupCard::xrayBackupCard(QWidget *parent) : QFrame(parent)
{
    setStyleSheet("XrayBackupCard { border: 1px solid #444; border-radius: 12px; }");
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 30, 30, 30);

    gnrlBtn *xrayBckStgsBtn = new gnrlBtn(
        QIcon(":/frontend-mechanics/resources/frontend-mechanics/settingsBtn_sub.png"),
        48, this);

    QLabel *optionsLabel = new QLabel("Backup your files", this);
    optionsLabel->setStyleSheet("font-size: 18px;");
    optionsLabel->setAlignment(Qt::AlignCenter);

    QLabel *description = new QLabel(
        "With these options over here, you can backup the files of your PC", this);
    description->setStyleSheet("font-size: 14px; color: #888;");
    description->setWordWrap(true);
    description->setAlignment(Qt::AlignCenter);

    m_bckType  = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/backup_type.png"), "Backup type", this);
    m_bckDest  = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/backup_destination.png"), "Backup destination", this);
    m_bckSch   = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/backup_schedule.png"), "Backup schedule", this);
    m_bckRules = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/file_rules.png"), "Backup rules", this);
    m_bckStgs  = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/xray-backup-new.png"), "Xray Backup - settings", this);

    QWidget *opsWidget = new QWidget(this);
    m_opsLayout = new QGridLayout(opsWidget);
    m_opsLayout->setSpacing(15);

    layout->addStretch(1);
    layout->addWidget(xrayBckStgsBtn, 0, Qt::AlignRight);
    layout->addWidget(optionsLabel);
    layout->addWidget(description);
    layout->addSpacing(8);
    layout->addWidget(opsWidget, 0, Qt::AlignCenter);
    layout->addStretch(1);
    layout->addWidget(m_bckStgs, 0, Qt::AlignCenter);
    //

    arrangeButtons(false);
}

void xrayBackupCard::resizeEvent(QResizeEvent *event)
{
    QFrame::resizeEvent(event);
    bool compact = event->size().width() < 600;
    if (compact != m_compact)
        arrangeButtons(compact);
}

void xrayBackupCard::arrangeButtons(bool compact)
{
    m_compact = compact;
    m_opsLayout->removeWidget(m_bckType);
    m_opsLayout->removeWidget(m_bckDest);
    m_opsLayout->removeWidget(m_bckSch);
    m_opsLayout->removeWidget(m_bckRules);

    if (compact) {
        m_opsLayout->addWidget(m_bckType,  0, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_bckDest,  1, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_bckSch,   2, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_bckRules, 3, 0, Qt::AlignCenter);
    } else {
        m_opsLayout->addWidget(m_bckType,  0, 0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_bckDest,  0, 1, Qt::AlignCenter);
        m_opsLayout->addWidget(m_bckSch,   0, 2, Qt::AlignCenter);
        m_opsLayout->addWidget(m_bckRules, 0, 3, Qt::AlignCenter);
    }
}
