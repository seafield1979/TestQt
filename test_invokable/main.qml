import QtQuick 2.15
import QtQuick.Controls 2.15

Window {
    width: 400
    height: 300
    color: "#ffffff"
    visible: true
    title: "Q_INVOKABLE サンプル"

    Column {
        anchors.centerIn: parent
        spacing: 10
        // ★ C++のプロパティ(text1)を表示
        // C++ の BackEnd クラス Q_PROPERTY text1 のプロパティを参照
        Text {
            text: "text1:" + myBackend.text1
            font.pixelSize: 24
            anchors.horizontalCenter: parent
        }
        Button {
            text: "C++の関数を呼ぶ"
            background: Rectangle {
                color: parent.pressed ? "#0055aa": "#0088ff"
                radius: 5
            }

            onClicked: {
                // main.cppで登録したQ_INVOKETED を使って呼び出し
                myBackend.processData("こんにちは！QMLからです。");
            }
        }
        Button {
            text: "C++の関数を呼ぶ2"
            background: Rectangle {
                color: parent.pressed ? "#0055aa": "#0088ff"
                radius: 5
            }

            onClicked: {
                // main.cppで登録した名前を使って呼び出し
                myBackend.processData2("12345");
            }
        }
    }
}