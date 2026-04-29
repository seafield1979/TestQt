#ifndef BACKEND_H
#define BACKEND_H

#include <QObject>
#include <QString>
#include <QDebug>

class BackEnd : public QObject
{
    Q_OBJECT
public:
    explicit BackEnd(QObject *parent = nullptr) : QObject(parent) {}

    // QMLから呼び出すメソッド (Q_INVOKABLEが必要)
    // Q_INVOKABLE void sendToCpp(const QString &msg) {
    //     qDebug() << "C++ received:" << msg;
    //     // 処理の結果をQMLに返すシグナルを出す
    //     emit messageReceived("C++ processed: " + msg);
    // }

signals:
    // ★C++からQMLへ送るシグナル
    void messageCtoQML(const QString &msg);

public slots:
    // ★QMLからのシグナルを受け取るためのスロットを定義
    // 通常Q_INVOKABLEで行いますが、スロットでも呼び出せます
    void sendToCpp(const QString &msg) {
        qDebug() << "C++ received:" << msg;
        // 処理の結果をQMLに返すシグナルを出す
        emit messageCtoQML("C++ to QML: " + msg);
    }
};


#endif // BACKEND_H
