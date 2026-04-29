import QtQuick 2.15
import QtQuick.Controls 2.15
//import com.example.backend 1.0 // C++で登録した名前をインポート

ApplicationWindow {
    visible: true
    width: 400
    height: 300
    // 【修正箇所】背景色を白に設定
    color: "#ffffff"
    title: "C++ QML Property Link"

    // C++クラスのインスタンス化
    // BackEnd {
    //     id: backend
    // }
    // C++からのシグナルを受け取る
    Connections {
        target: BackEnd
        // function onMessageReceived(msg) {
        //     statusText.text = msg
        // }
    }

    Column {
        anchors.centerIn: parent
        spacing: 20

        Text {
            text: "Counter: " + BackEnd.counter // C++のプロパティを読み込み
            font.pixelSize: 24
            anchors.horizontalCenter: parent
        }

        Button {
            text: "Increment"
            // 背景
            background: Rectangle {
                color: parent.pressed ? "#0055aa": "#0088ff"
                radius: 5   // 角丸
            }
            onClicked: {
                // QMLからC++のプロパティを直接更新
                BackEnd.counter += 1
            }
        }
    }
}