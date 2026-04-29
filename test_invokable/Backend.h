#ifndef BACKEND_H
#define BACKEND_H

#include <QObject>
#include <QDebug>

class Backend : public QObject
{
    Q_OBJECT

    // QMLからアクセス可能にするプロパティ
    // Q_PROPERTY(型 プロパティ名 READ getter WRITE setter NOTIFY signal)
    Q_PROPERTY(QString text1 READ text1 WRITE setText1 NOTIFY textChanged)

signals:
    void textChanged(); // 値が変化した時に飛ぶ信号

public:
    explicit Backend(QObject *parent = nullptr) : QObject(parent) {}

    // QMLから呼び出したい関数にマクロを付与
    Q_INVOKABLE void processData(const QString &data) {
        qDebug() << "C++側で受信したデータ:" << data;
        //m_text1 = data;
        setText1(data);
    }
    Q_INVOKABLE void processData2(const int value) {
        qDebug() << "C++側で受信したデータ:" << value;
        setText1(QString::number(value));
    }

    QString text1() const { return m_text1; }
    void setText1(QString text) {
        if (m_text1 != text) {
            m_text1 = text;
            emit textChanged(); // QMLに通知
        }
    }

private:
    QString m_text1;
};

#endif // BACKEND_H