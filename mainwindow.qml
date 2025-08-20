import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import Qt.labs.platform 1.1
import Controller 1.0

ApplicationWindow {
    id: window
    width: 800
    height: 600
    visible: true
    title: "Word Counter"

    property string filePath: ""
    property bool started: false
    property int maxCount: 1   // защита ниже: всегда >= 1

    ColumnLayout {
        anchors.fill: parent
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Button {
                text: "Открыть"
                onClicked: fileDialog.open()
            }

            Button {
                text: "Старт"
                enabled: filePath.length > 0 && !started
                onClicked: {
                             started = true;                 // оптимистично блокируем UI
                             controller.processingStart();
                         }
            }

            Button {
                text: "Пауза/Возобновить"
                enabled: started
                onClicked: controller.pauseResume()
            }

            Button {
                text: "Отмена"
                onClicked: controller.cancel()
            }

            Text {
                text: "Текущий файл: " + filePath
                font.pixelSize: 16
                Layout.fillWidth: true
                elide: Text.ElideRight
                textFormat: Text.PlainText
                renderType: Text.NativeRendering
                verticalAlignment: Text.AlignVCenter
            }
        }

        ProgressBar {
            id: progressBar
            Layout.fillWidth: true
            value: 0
        }

        // Гистограмма (виртуализованный список)
        Rectangle {
            id: histogram
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "white"
            border.color: "black"
            clip: true

            // Константы компоновки
            readonly property int padding: 8
            readonly property int nameColWidth: 220
            readonly property int countColWidth: 70
            // Масштаб 1 раза на контейнер (без зависимостей от динамических ширин Text)
            readonly property real barScale: Math.max(width - padding*2 - nameColWidth - countColWidth - 12, 0) / Math.max(maxCount, 1)

            ListView {
                id: view
                anchors.fill: parent
                anchors.margins: histogram.padding
                model: histogramModel
                clip: true
                boundsBehavior: Flickable.StopAtBounds
                cacheBuffer: 2000

                ScrollBar.vertical: ScrollBar {}

                delegate: Item {
                    width: ListView.view.width - histogram.padding*2
                    height: 28

                    Row {
                        anchors.fill: parent
                        spacing: 8

                        Text {
                            width: histogram.nameColWidth
                            height: parent.height
                            text: model.name
                            elide: Text.ElideRight
                            verticalAlignment: Text.AlignVCenter
                            textFormat: Text.PlainText
                            renderType: Text.NativeRendering
                            font.pixelSize: 16
                        }

                        Text {
                            width: histogram.countColWidth
                            height: parent.height
                            text: model.count
                            horizontalAlignment: Text.AlignRight
                            verticalAlignment: Text.AlignVCenter
                            textFormat: Text.PlainText
                            renderType: Text.NativeRendering
                            font.pixelSize: 16
                        }

                        Rectangle {
                            id: bar
                            height: 18
                            radius: 3
                            // без привязки к window.width и без чтения реальных ширин текстов
                            width: Math.round(model.count * histogram.barScale)
                            anchors.verticalCenter: parent.verticalCenter
                            color: "#4682b4"
                        }

                        // заполнитель, чтобы строка была одинаковой ширины
                        Item { Layout.fillWidth: true; visible: false }
                    }
                }
            }
        }
    }

    FileDialog {
        id: fileDialog
        title: "Выберите файл"
        onAccepted: {
            // Qt.labs.platform: file — QUrl; безопасное преобразование
            const url = fileDialog.file || fileDialog.currentFile;
            filePath = url && url.toLocalFile ? url.toLocalFile() : String(url).replace(/^(file:\/{3})/,"");
            started = false;
            controller.openFile(filePath);
        }
    }

    Controller {
        id: controller

        onProgressChanged: function(progress) {
            // ожидается 0..1; если у вас 0..100 — делите на 100
            progressBar.value = progress
        }

        onChangeMaxWords: function(max) {
            // фикс: проверяем max, а не maxCount
            maxCount = Math.max(1, (max || 0))
        }

        onTopWordsChanged: function(words) {
            // если модель предоставляет метод reset — обновляем
            if (histogramModel && histogramModel.reset)
                histogramModel.reset(words)
        }

        onFinished:  {
            started = false;
            console.log("Обработка завершена")
        }
        onCancelled: {
            started = false;
            console.log("Обработка отменена")
        }
    }

    Component.onCompleted: {
        console.log("Model is loaded:", histogramModel)
    }
}
