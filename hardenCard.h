#pragma once

#include <QFrame>
#include <QGridLayout>

class DockButton;

class HardenCard : public QFrame
{
    Q_OBJECT
public:
    explicit HardenCard(QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;
    void arrangeButtons(bool compact);

    QGridLayout *m_opsLayout;
    DockButton *m_vivaldi;
    DockButton *m_firefox;
    DockButton *m_brave;
    DockButton *m_floorp;
    DockButton *m_zenBrowser;
    bool m_compact = false;
};
