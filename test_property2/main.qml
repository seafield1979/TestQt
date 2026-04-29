import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 500
    height: 400
    color: "#ffffff"
    title: "Q_PROPERTY Demo"

    // C++ クラスのインスタンス化
    // BackEnd {
    //     id: sensor
    //     sensorId: "SN-777-GOLD" // CONSTANT なので初期化のみ可能
    //     value: 0
    //     active: true           // MEMBER プロパティへの書き込み
    // }

    Column {
        anchors.centerIn: parent
        spacing: 15

        Text {
            text: "Sensor ID: " + BackEnd.sensorId
            font.pixelSize: 24
            font.bold: true
        }

        CheckBox {
            text: "Active (MEMBER property)"
            //font.pixelSize: 24
            checked: BackEnd.active
            onClicked: BackEnd.active = checked // 直接メンバ変数が書き換わる
            // テキストの色を明示的に指定
            // contentItem: Text {
            //     text: control.text
            //     font.pixelSize: 18
            //     color: "#333333" // 濃い色を指定して同化を防ぐ
            //     verticalAlignment: Text.AlignVCenter
            //     leftPadding: control.indicator.width + control.spacing
            // }
        }
        // NOTIFY(statusChanged) により、value が変わると自動でここも再描画される
        Text {
            text: "Status: " + BackEnd.status
            font.pixelSize: 24
            color: BackEnd.status === "Warning" ? "red" : "green"
        }

        // READ / WRITE プロパティとのバインディング
        Slider {
            id: valueSlider
            font.pixelSize: 24
            from: 0
            to: 20
            value: BackEnd.value
            onMoved: BackEnd.value = value // WRITE(setValue) が呼ばれる
        }

        Text {
            text: "Current Value: " + BackEnd.value
        }

        // RESET 機能の呼び出し (QMLからは直接 RESET を呼ぶプロパティ構文はないため
        // 必要なら Q_INVOKABLE な関数経由で呼ぶのが一般的ですが、
        // 今回は動作確認のため threshold を直接リセットするロジックを想定)
        Button {
            text: "Reset Threshold"
            onClicked: {
                // ここでは threshold は READ/WRITE なので直接書き換え可能
                BackEnd.threshold = 10.5
            }
        }

    }
}