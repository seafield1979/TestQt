#ifndef COMMUNICATOR_H
#define COMMUNICATOR_H

#include <QObject>
#include <QString>
#include <QDebug>

class Communicator : public QObject
{
    Q_OBJECT
public:
    explicit Communicator(QObject *parent = nullptr) : QObject(parent) {}

    // QMLから呼び出すメソッド (Q_INVOKABLEが必要)
    Q_INVOKABLE void sendToCpp(const QString &msg) {
        qDebug() << "C++ received:" << msg;
        // 処理の結果をQMLに返すシグナルを出す
        emit messageReceived("C++ processed: " + msg);
    }

signals:
    // C++からQMLへ送るシグナル
    void messageReceived(const QString &msg);
};


#endif // COMMUNICATOR_H
