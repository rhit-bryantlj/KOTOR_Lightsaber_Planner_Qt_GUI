#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "savemanager.h"
#include "Lightsaber.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    Lightsaber ls;
    SaveManager sm(&ls);

    engine.rootContext()->setContextProperty("beSM", &sm);
    engine.rootContext()->setContextProperty("beLS", &ls);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("KotorLightsaberApp", "Main");

    return QCoreApplication::exec();
}
