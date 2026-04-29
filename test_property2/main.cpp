#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "Backend.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    // BackEndクラスのインスタンスを作成
    BackEnd backend("test");

    // QMLから "BackEnd" という名前でアクセスできるようにする
    engine.rootContext()->setContextProperty(
        "BackEnd",
        &backend
        );

    // QMLファイルを読み込む
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    return app.exec();
}