#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QIcon>
#include "backend.h"

int main(int argc, char *argv[]) {
    qputenv("QT_QUICK_CONTROLS_MOBILE", "1");
    qputenv("QT_AUTO_SCREEN_SCALE_FACTOR", "1");

    QGuiApplication app(argc, argv);
    app.setApplicationName("Touchino");
    app.setOrganizationName("Touchino");

    Backend backend;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("backend", &backend);

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

    engine.loadFromModule("Touchino", "Main");

    return app.exec();
}
