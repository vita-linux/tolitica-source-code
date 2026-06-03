#include <QProcess>

// Our own classes
#include "flatpakChecker.h"

FlatpakChecker::FlatpakChecker(QObject *parent)
    : QObject(parent)
{
    // The logic to detect Flatpak on the system will go right here
    int exitCode = QProcess::execute("which", QStringList() << "flatpak");

    m_isEnabled = (exitCode == 0);
}

bool FlatpakChecker::isFlatpakEnabled() const {
    return m_isEnabled;
}
