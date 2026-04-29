import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
        width: 400
        height: 300
        title: "Test Signal"
        color: "#ffffff"

    // C++からのシグナルを受け取る
    Connections {
        target: BackEnd // C++のクラスのインスタンスを指定
        function onMessageCtoQML(msg) {
            statusText.text = msg
        }
    }

    Column {
        anchors.centerIn: parent
        spacing: 10

        Button {
            text: "C++に送る"
            background: Rectangle {
                color: parent.pressed ? "#0055aa": "#0088ff"
                radius: 5   // 角丸
            }
            contentItem: Text {
                text: parent.text
                color: "white"
                font.pixelSize: 16
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
            }

            onClicked: {
                // ★C++のシグナルを呼び出す
                BackEnd.sendToCpp("Hello from QML!")
            }
        }

        Text {
            id: statusText
            text: "Waiting..."
        }
    }
}