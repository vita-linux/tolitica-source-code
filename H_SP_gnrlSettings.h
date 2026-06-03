#pragma once

#include "just-test/flatpakChecker.h"
#include "toggleSwitch.h"
#include <QFrame>
#include <QGridLayout>
#include <optional>

class DockButton;

class H_SP_gnrlSettings : public QFrame
{
    Q_OBJECT
public:
    explicit H_SP_gnrlSettings(QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;
    void arrangeButtons(bool compact);

    QGridLayout *m_opsLayout;
    DockButton *m_cleanCache;
    DockButton *m_updateSys;
    DockButton *m_rm_un_pkgs;
    DockButton *m_rmDBlock;
    DockButton *m_rankMirrors;
    DockButton *m_preCompilePkgs;
    ToggleSwitch *m_flatpakToggle;
    bool m_compact = false;

private:
    FlatpakChecker *m_flatpakChecker;
    bool m_isFlatpakEnabled;
};
