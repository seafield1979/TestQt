#ifndef BACKEND_H
#define BACKEND_H

#include <QObject>

class BackEnd : public QObject
{
    Q_OBJECT
    // QMLからアクセス可能にするプロパティ
    Q_PROPERTY(int counter READ counter WRITE setCounter NOTIFY counterChanged)

public:
    explicit BackEnd(QObject *parent = nullptr) : QObject(parent), m_counter(0) {}

    int counter() const { return m_counter; }

    void setCounter(int value) {
        if (m_counter != value) {
            m_counter = value;
            emit counterChanged(); // QMLに通知
        }
    }

signals:
    void counterChanged(); // 値が変化した時に飛ぶ信号

private:
    int m_counter;
};

#endif // BACKEND_H