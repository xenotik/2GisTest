#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "controller.h"
#include "histogrammodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    auto model = new HistogramModel();
    Controller controller(model);
    engine.rootContext()->setContextProperty("histogramModel", model);

    // Регистрация типов
    qmlRegisterType<Controller>("Controller", 1, 0, "Controller");
    qmlRegisterType<HistogramModel>("Models", 1, 0, "HistogramModel");


    const QUrl url("qrc:/qmlFiles/mainwindow.qml");
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
                         if (!obj && url == objUrl)
                             QCoreApplication::exit(-1);
                     }, Qt::QueuedConnection);

    QObject::connect(&controller, &Controller::cancelled,
                     &app, [model]() {
                            model->clear();
                     }, Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}
