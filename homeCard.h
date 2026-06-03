#pragma once

#include <QFrame>
#include <QGridLayout>

class DockButton;

class HomeCard : public QFrame
{
    Q_OBJECT
public:
    explicit HomeCard(QWidget *parent = nullptr);
    DockButton* generalBtn() const { return m_general; }

protected:
    void resizeEvent(QResizeEvent *event) override;
    void arrangeButtons(bool compact);

    QGridLayout *m_opsLayout;
    DockButton *m_privacy;
    DockButton *m_general;
    DockButton *m_theming;
    bool m_compact = false;
};
