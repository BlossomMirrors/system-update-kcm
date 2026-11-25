#include "updatehelper.h"
#include "../updatehelperdbus.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>

#include <KLocalizedString>

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("kcm_software_update_helper"));
    KLocalizedString::setApplicationDomain("kcm_software_update");

    // Started from autostart at login rather than by D-Bus activation
    const bool resident = app.arguments().contains(QStringLiteral("--resident"));

    UpdateHelper helper;
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.registerObject(QLatin1String(HELPER_PATH), &helper,
                            QDBusConnection::ExportScriptableSlots
                                | QDBusConnection::ExportScriptableSignals))
        return 1;
    if (!bus.registerService(QLatin1String(HELPER_SERVICE))) {
        // Another instance already owns the running upgrade; keep that one around
        if (resident) {
            QDBusMessage msg = QDBusMessage::createMethodCall(
                QLatin1String(HELPER_SERVICE), QLatin1String(HELPER_PATH),
                QLatin1String(HELPER_IFACE), QStringLiteral("StayResident"));
            msg.setAutoStartService(false);
            bus.call(msg);
            return 0;
        }
        return 1;
    }
    helper.setResident(resident);

    return app.exec();
}
