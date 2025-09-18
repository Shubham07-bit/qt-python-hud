#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "dronehud.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    
    // Set application properties
    QGuiApplication::setApplicationName("DroneHUD");
    QGuiApplication::setApplicationVersion("1.0.0");
    QGuiApplication::setOrganizationName("DroneHUD Project");
    
    // Create the backend
    DroneHUD droneHUD;
    
    // Setup QML engine
    QQmlApplicationEngine engine;
    
    // Register the backend with QML
    engine.rootContext()->setContextProperty("backend", &droneHUD);
    
    // Load the main QML file
    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    
    engine.load(url);
    
    return app.exec();
}