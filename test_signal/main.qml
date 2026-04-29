import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
        width: 400
        height: 300
        title: "Sample App"

        // 【修正箇所】背景色を白に設定
        color: "#ffffff"

    // C++からのシグナルを受け取る
    Connections {
        target: myCommunicator
        function onMessageReceived(msg) {
            statusText.text = msg
        }
    }

    Column {
        anchors.centerIn: parent
        spacing: 10

        Button {
            text: "C++に送る"
            // 背景
            background: Rectangle {
                color: parent.pressed ? "#0055aa": "#0088ff"
                radius: 5   // 角丸
            }
            // 文字のカスタマイズ
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 16
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            onClicked: {
                // C++のメソッドを呼び出し
                myCommunicator.sendToCpp("Hello from QML!")
            }
        }

        Text {
            id: statusText
            text: "Waiting..."
        }
    }
}