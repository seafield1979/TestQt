#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "backend.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    // QML側で "MyLib 1.0" として BackEnd クラスを使えるように登録
    // qmlRegisterType<BackEnd>("com.example.backend", 1, 0, "BackEnd");

    BackEnd backend;
    engine.rootContext()->setContextProperty(
        "BackEnd",
        &backend
        );

    //QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    return app.exec();
}