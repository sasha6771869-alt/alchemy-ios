import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    width: 430
    height: 932
    visible: true
    title: "Лавка алхимика"
    color: "#1a1a2e"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        anchors.topMargin: 50
        spacing: 15

        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "Очки: " + alchemy.score
                color: "#f1c40f"
                font.pixelSize: 22
                font.bold: true
            }
            Item { Layout.fillWidth: true }
            Button {
                text: "Слить котел"
                onClicked: alchemy.clearCauldron()
            }
        }

        Rectangle {
            Layout.fillWidth: true
            height: 110
            radius: 16
            color: "#16213e"
            border.color: "#0f3460"
            border.width: 2

            Text {
                anchors.fill: parent
                anchors.margins: 12
                text: alchemy.currentOrderText
                color: "#ecf0f1"
                font.pixelSize: 15
                wrapMode: Text.WordWrap
                verticalAlignment: Text.AlignVCenter
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            Rectangle {
                id: cauldron
                width: 220
                height: 220
                radius: 110
                anchors.centerIn: parent
                color: "#0f3460"
                border.color: "#e94560"
                border.width: 4
                clip: true

                Rectangle {
                    anchors.bottom: parent.bottom
                    width: parent.width
                    height: parent.height * 0.75
                    color: alchemy.liquidColor
                    Behavior on color { ColorAnimation { duration: 400 } }
                }

                Column {
                    anchors.centerIn: parent
                    spacing: 4
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: alchemy.potionStateName
                        color: "white"
                        font.bold: true
                        font.pixelSize: 16
                    }
                    Text {
                        anchors.horizontalCenter: parent.horizontalCenter
                        text: "Готовность: " + alchemy.brewProgress + "%"
                        color: "#f1c40f"
                        font.pixelSize: 14
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 20
            Text {
                text: "Температура: " + alchemy.temperature + "°C"
                color: alchemy.temperature > 100 ? "#e74c3c" : "#2ecc71"
                font.pixelSize: 16
                font.bold: true
            }
            Item { Layout.fillWidth: true }
            Text {
                text: "Токсичность: " + alchemy.toxicity + "%"
                color: alchemy.toxicity > 20 ? "#e74c3c" : "#3498db"
                font.pixelSize: 16
                font.bold: true
            }
        }

        Text {
            Layout.fillWidth: true
            text: alchemy.statusMessage
            color: "#bdc3c7"
            font.pixelSize: 14
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
        }

        GridLayout {
            Layout.fillWidth: true
            columns: 2
            rowSpacing: 10
            columnSpacing: 10

            Button {
                Layout.fillWidth: true
                text: "Лунный папоротник"
                onClicked: alchemy.addIngredient("moon_fern")
            }
            Button {
                Layout.fillWidth: true
                text: "Глаз совы"
                onClicked: alchemy.addIngredient("owl_eye")
            }
            Button {
                Layout.fillWidth: true
                text: "Огненный корень"
                onClicked: alchemy.addIngredient("fire_root")
            }
            Button {
                Layout.fillWidth: true
                text: "Кристальная пыль"
                onClicked: alchemy.addIngredient("crystal_dust")
            }
            Button {
                Layout.fillWidth: true
                Layout.columnSpan: 2
                text: "Лист мяты (Очистка токсинов)"
                onClicked: alchemy.addIngredient("mint_leaf")
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            Button {
                Layout.fillWidth: true
                height: 50
                text: "Огонь (Вкл/Выкл)"
                onClicked: alchemy.toggleHeat()
            }
            Button {
                Layout.fillWidth: true
                height: 50
                text: "Выдать заказ"
                onClicked: alchemy.servePotion()
            }
        }
    }
}
