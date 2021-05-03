import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtGraphicalEffects 1.15

import Boxit 1.0

Popup {
    id: popup
    x: (parent.width-width)-10
    y: (parent.height-height)-10
    width: parent.width/3
    closePolicy: Popup.NoAutoClose
    enter: Transition {
        NumberAnimation{
            easing.type: Easing.InCubic
            property: "y"
            from: mainWindow.height
            to:(mainWindow.height-popup.height)-50
        }

    }
    exit: Transition {
        NumberAnimation{
            property: "y"
            easing.type: Easing.OutCubic
            to: mainWindow.height
            from:(mainWindow.height-popup.height)-50
        }

    }

    background: Item{

        Rectangle{
            color: systemPalette.alternateBase
            radius: 2
            anchors.fill: parent
            anchors.margins: 8
            id: bgPane
        }
        layer.enabled: true
        layer.effect: DropShadow {
            verticalOffset: -1
            radius: 8.0
            samples: 14
            color: "#80000000"
        }
    }
    ColumnLayout{
        anchors.fill: parent
        Label {
            Layout.fillWidth: true
            id: popupLabel
        }
        RowLayout{
            Layout.fillWidth: true
            ProgressBar{
                Layout.fillWidth: true
                id: progress
                value: 100
                from:0
                to:100
            }
            Label{
                visible: progress.value<100
                Layout.preferredWidth: parent.width/10
                text: progress.value+"%"

            }
        }
        Label {
            visible: pendingList.length>0
            Layout.fillWidth: true
            id: pendingLabel
            text: pendingList.length + " pending"
        }
    }
    Connections{
        target: FsService
        function onProgressChange() {
            progress.value = val;
            if(val===100){
                startUpload();
            }

        }
    }

}
