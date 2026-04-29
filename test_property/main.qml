import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 400
    height: 300
    color: "#ffffff"
    title: "C++ QML Property Link"

    Column {
        anchors.centerIn: parent
        spacing: 20

        Text {
            // C++ のプロパティを表示
            text: "Counter: " + BackEnd.counter
            font.pixelSize: 24
            anchors.horizontalCenter: parent
        }
        Text {
            // C++ のプロパティを表示
            text: "Counter: " + BackEnd.counter2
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
                BackEnd.counter += 1    // ★★★
            }
        }
        Button {
            text: "Increment2"
            // 背景
            background: Rectangle {
                color: parent.pressed ? "#0055aa": "#0088ff"
                radius: 5   // 角丸
            }
            onClicked: {
                // QMLからC++のプロパティを直接更新
                BackEnd.counter2 += 1    // ★★★
            }
        }
    }
}