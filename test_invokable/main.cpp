#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "backend.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    Backend backend; // インスタンス化
    QQmlApplicationEngine engine;

    // "myBackend" という名前でQML側からアクセスできるようにする
    engine.rootContext()->setContextProperty("myBackend", &backend);

    const QUrl url(QStringLiteral("qrc:/main.qml"));
    engine.load(url);

    return app.exec();
}