
#include <QVBoxLayout>
#include <QLabel>
#include <QResizeEvent>

// OUR OWN CLASSES
#include "H_SP_gnrlSettings.h"
#include "dockButton.h"
#include "toggleSwitch.h"
// Classes for testing
#include "just-test/flatpakChecker.h"

H_SP_gnrlSettings::H_SP_gnrlSettings(QWidget *parent)
    : QFrame(parent)
    , m_flatpakChecker(new FlatpakChecker(this))
    , m_isFlatpakEnabled(m_flatpakChecker->isFlatpakEnabled())
{
    setStyleSheet("GnrlSettings { border: 1px solid #444; border-radius: 12px; }");
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 30, 30, 30);

    QLabel *optionsLabel = new QLabel("General Settings", this);
    optionsLabel->setStyleSheet("font-size: 18px;");
    optionsLabel->setAlignment(Qt::AlignCenter);

    QLabel *description = new QLabel(
        "This are some useful general options you can use to tweak your system"
    );
    description->setStyleSheet("font-size: 14px; color: #888;");
    description->setWordWrap(true);
    description->setAlignment(Qt::AlignCenter);

    // General Btns
    m_cleanCache = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/clean-cache-1.png"),
        "Clean Cache", this);
    m_updateSys = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/update-system.svg"),
        "Update System", this);
    m_rm_un_pkgs = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/rm-un-pkgs.png"),
        "Remove unused packages", this);
    m_rmDBlock = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/rmDBlock.png"),
        "Remove DBlock", this);
    m_rankMirrors = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/rankMirrors.png"),
        "Rank mirrors", this);
    m_preCompilePkgs = new DockButton(QIcon(":/frontend-mechanics/resources/frontend-mechanics/pre-compile-pkgs.svg"),
        "Re-compile pkgs", this);


    // ==== Toggle switches
        // * == Flatpak ToggleSwitch == * //
            // * = PRE-requisites = * //
    QIcon *flatpakIcon = new QIcon(":/icons/resources/icons/flatpak.png");
    QString flatpakIcon_Str = "Flatpak Support";
    // Class_Instance: FLATPAK
    m_flatpakToggle =  new ToggleSwitch(
        flatpakIcon,
        &flatpakIcon_Str,
        &m_isFlatpakEnabled,
        [this](QObject* parent,
            QCheckBox* checkbox,
            std::function<void(bool)> callback){
                callback(true);
            },
        this
    );

    QWidget *opsWidget = new QWidget(this);
    m_opsLayout = new QGridLayout(opsWidget);
    m_opsLayout->setSpacing(15);
    m_opsLayout->setHorizontalSpacing(40);

    layout->addStretch(1);
    layout->addWidget(optionsLabel);
    layout->addWidget(description);
    layout->addSpacing(8);
    layout->addWidget(opsWidget, 0, Qt::AlignCenter);
    layout->addStretch(1);

    arrangeButtons(false);
}

void H_SP_gnrlSettings::resizeEvent(QResizeEvent *event)
{
    QFrame::resizeEvent(event);
    bool compact = event->size().width() < 600;
    if (compact != m_compact) {
        m_compact = compact;
        arrangeButtons(compact);
    }
}

void H_SP_gnrlSettings::arrangeButtons(bool compact)
{
    m_compact = compact;

    // Clear existing widgets from layout
    QLayoutItem *child;
    while ((child = m_opsLayout->takeAt(0)) != nullptr) {
        if (child->widget()) {
            child->widget()->setParent(nullptr);
        }
        delete child;
    }

    // m_opsLayout->removeWidget(m_cleanCache);
    // m_opsLayout->removeWidget(m_updateSys);
    // m_opsLayout->removeWidget(m_rm_un_pkgs);
    // m_opsLayout->removeWidget(m_rmDBlock);
    // m_opsLayout->removeWidget(m_rankMirrors);
    // m_opsLayout->removeWidget(m_preCompilePkgs);
    // m_opsLayout->addStretch();
    // // External objects
    // m_opsLayout->removeWidget(flatpakToggle);

    if (compact) {
        m_opsLayout->addWidget(m_cleanCache,     0,0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_updateSys,      1,0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_rm_un_pkgs,     2,0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_rmDBlock,       3,0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_rankMirrors,    4,0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_preCompilePkgs, 5,0, Qt::AlignCenter);
        // External objects
        m_opsLayout->addWidget(m_flatpakToggle->container(), 6,0, Qt::AlignRight);
    } else {
        m_opsLayout->addWidget(m_cleanCache,     0,0, Qt::AlignCenter);
        m_opsLayout->addWidget(m_updateSys,      0,1, Qt::AlignCenter);
        m_opsLayout->addWidget(m_rm_un_pkgs,     0,2, Qt::AlignCenter);
        m_opsLayout->addWidget(m_rmDBlock,       0,3, Qt::AlignCenter);
        m_opsLayout->addWidget(m_rankMirrors,    0,4, Qt::AlignCenter);
        m_opsLayout->addWidget(m_preCompilePkgs, 0,5, Qt::AlignCenter);
        // External objects
        m_opsLayout->addWidget(m_flatpakToggle->container(), 0,6, Qt::AlignRight);
    }
}
