#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "Backend.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    BackEnd backend; // C++のクラスのインスタンスを作成

    // QMLから "myCommunicator" という名前でアクセスできるようにする
    engine.rootContext()->setContextProperty(
        "BackEnd",
        &backend
    );

    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    return app.exec();
}
