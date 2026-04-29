#ifndef BACKEND_H
#define BACKEND_H
#include <QObject>
#include <QString>
#include <QDebug>

class BackEnd : public QObject
{
    Q_OBJECT

    // 1. 基本：読み書き + 変更通知 (READ, WRITE, NOTIFY)
    Q_PROPERTY(int value READ value WRITE setValue NOTIFY valueChanged)

    // 2. 読み取り専用 (READのみ)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)

    // 3. 定数：一度設定したら変わらない (CONSTANT)
    Q_PROPERTY(QString sensorId READ sensorId CONSTANT)

    // 4. リセット機能付き (RESET)
    Q_PROPERTY(double threshold READ threshold WRITE setThreshold RESET resetThreshold)

    // 5. メンバ変数を直接指定 (MEMBER) - getter/setterを書かずに済む
    Q_PROPERTY(bool active MEMBER m_active NOTIFY activeChanged)

public:
    explicit BackEnd(QString id, QObject *parent = nullptr)
        : QObject(parent), m_sensorId(id), m_value(0), m_threshold(10.5), m_active(false) {
        // activeChanged シグナルと処理を接続
        connect(this, &BackEnd::activeChanged, this, [this]() {
            if (m_active) {
                qDebug() << "センサーが起動しました。計測を開始します...";
                // ここに起動時のロジックを書く
            } else {
                qDebug() << "センサーが停止しました。";
            }
        });

    }

    // Getter
    int value() const {
        return m_value;
    }
    QString status() const {
        return m_value > m_threshold ? "Warning" : "Normal";
    }
    QString sensorId() const {
        return m_sensorId;
    }
    double threshold() const {
        return m_threshold;
    }

    // Setter
    void setValue(int newValue) {
        if (m_value == newValue) return;
        m_value = newValue;
        emit valueChanged();  // 通知
        emit statusChanged(); // statusも連動して変わるため
    }

    void setThreshold(double t) {
        m_threshold = t;
    }

    // Reset
    void resetThreshold() {
        m_threshold = 10.5;
    }

signals:
    void valueChanged();
    void statusChanged();
    void activeChanged();

private:
    int m_value;
    QString m_sensorId;
    double m_threshold;
    bool m_active;
};
#endif // BACKEND_H
