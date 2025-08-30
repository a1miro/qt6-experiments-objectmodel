#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "myobjectmodel.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    MyObjectModel model;
    engine.rootContext()->setContextProperty("myObjectModel", &model);

    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/MyObjectModel/main.qml")));
    return app.exec();
}