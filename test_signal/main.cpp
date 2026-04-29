#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "communicator.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    Communicator communicator;

    // QMLから "myCommunicator" という名前でアクセスできるようにする
    engine.rootContext()->setContextProperty(
        "myCommunicator",
        &communicator
    );

    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
    //engine.load(QUrl(QStringLiteral("qrc:/main.qml")));   // 2つめのウィンドウ

    return app.exec();
}
