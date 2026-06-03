#pragma once

#include <QFrame>
#include <QGridLayout>

class DockButton;

class xrayBackupCard : public QFrame {
    Q_OBJECT
public:
    explicit xrayBackupCard(QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void arrangeButtons(bool compact);

    QGridLayout *m_opsLayout;
    DockButton *m_bckType;
    DockButton *m_bckDest;
    DockButton *m_bckSch;
    DockButton *m_bckRules;
    DockButton *m_bckStgs;
    bool m_compact = false;
};
