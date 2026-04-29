#ifndef BACKEND_H
#define BACKEND_H

#include <QObject>

class BackEnd : public QObject
{
    Q_OBJECT
    // ★1 QMLからアクセス可能にするプロパティ
    // Q_PROPERTY(型 プロパティ名 READ getter WRITE setter NOTIFY signal)
    Q_PROPERTY(int counter READ counter WRITE setCounter NOTIFY counterChanged)
    Q_PROPERTY(int counter2 READ counter2 WRITE setCounter2 NOTIFY counterChanged2)


public:
    /*
     * 1. explicit（エクプリシット）
    これは 「意図しない型変換を防ぐ」 ためのキーワードです。
    もし explicit がないと、コンパイラが気を利かせて「数値の 0 を BackEnd オブジェクトに勝手に変換して代入する」といった挙動を許してしまうことがあります。
    これを付けることで、「明示的に BackEnd(...) と書いた時だけインスタンス化を許可する」という安全策をとっています。

    2. QObject *parent = nullptr
    Qtの 「オブジェクトツリー（親子関係）」 を管理するための引数です。
    親の指定: parent に別のQtオブジェクト（例えば MainWindow など）を渡すと、そのオブジェクトが「親」になります。
    自動メモリ管理: 親が削除（メモリ解放）されると、その「子」であるこの BackEnd も自動的に削除されます。これにより、C++特有のメモリリーク（消し忘れ）を防げます。
    = nullptr: 親を指定しなくても動くように、デフォルト値を「空（なし）」に設定しています。

    3. : QObject(parent)（初期化子リスト）
    自分の親クラス（基底クラス）である QObject のコンストラクタを呼び出しています。
    BackEnd は QObject の機能を継承しているため、自分を初期化する前に、まず「土台」となる QObject に親（parent）の情報を渡して初期化してもらう必要があります。

    4. m_counter(0)
    メンバ変数 m_counter を 0 で初期化しています。
    m_counter = 0; と書くのと似ていますが、この「初期化子リスト」で書くほうが、C++の動作としてはより効率的で推奨される書き方です。
     */
    explicit BackEnd(QObject *parent = nullptr) : QObject(parent), m_counter(0),m_counter2(0) {}

    // ★2 プロパティのゲッターとセッター
    int counter() const { return m_counter; }
    int counter2() const { return m_counter2; }

    void setCounter(int value) {
        if (m_counter != value) {
            m_counter = value;
            emit counterChanged(); // QMLに通知
        }
    }
    void setCounter2(int value) {
        if (m_counter2 != value) {
            m_counter2 = value;
            emit counterChanged2(); // QMLに通知
        }
    }

signals:
    // ★3 プロパティの変更を通知するシグナル
    void counterChanged(); // 値が変化した時に飛ぶ信号
    void counterChanged2(); // 値が変化した時に飛ぶ信号

private:
    // ★4 プロパティの値を保持するメンバ変数
    int m_counter;
    int m_counter2;
};

#endif // BACKEND_H