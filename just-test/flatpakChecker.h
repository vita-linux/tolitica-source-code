#pragma once
#include <QObject>

class FlatpakChecker : public QObject {
    Q_OBJECT

public:
    explicit FlatpakChecker(QObject *parent = nullptr);

    // This will hold the actual status after detection runs
    bool isFlatpakEnabled() const;

private:
    bool m_isEnabled = false;
};
