import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtGraphicalEffects 1.15

import Boxit 1.0

import "./Utils.js" as Utils

ApplicationWindow {
    width: 640
    height: 480
    visible: true
    title: "BoxIt2"
    id: mainWindow

    property var pendingList: []

    property var basename: (str)=>
                           {
                               return (str.slice(str.lastIndexOf("/")+1))
                           }

    property var startUpload: ()=>{
                                  if(pendingList.length>0){
                                      let file = pendingList.shift();
                                      pendingListChanged();
                                      FsService.sendFile(file)

                                      popupLabel.text = basename(file);

                                      popup.open();

                                  } else {
                                      popup.close();
                                  }

                              }

    property var selected: []

    header: ToolBar{
        RowLayout {
            anchors.fill: parent
            ToolButton {
                icon.name: "draw-arrow-back"
                onClicked: {
                    currentFolders.pop();
                    currentFoldersChanged();
                }
            }
            Pane{
                Layout.fillWidth: true
                padding: 0
                background: Rectangle{
                    radius: 4
                    color: systemPalette.alternateBase
                    border.color: systemPalette.mid
                    clip: true
                }
                RowLayout{
                    spacing: 0
                    anchors.top:parent.top
                    anchors.bottom: parent.bottom
                    anchors.left: parent.left
                    clip: true
                    Repeater {
                        model: currentFolders
                        Label{
                            Layout.fillWidth: false
                            clip: true
                            background: Rectangle{
                                color:
                                    pathLabelMouseArea.containsPress
                                    ?Utils.withAlpha(systemPalette.highlight,0.5)
                                    :pathLabelMouseArea.containsMouse?Utils.withAlpha(systemPalette.dark,0.5):"transparent"
                            }

                            MouseArea{
                                id: pathLabelMouseArea
                                hoverEnabled: true
                                anchors.fill: parent
                                onClicked: {
                                    currentFolders.splice(index+1);
                                    currentFoldersChanged();
                                }
                            }
                            padding: 5
                            text: modelData
                        }
                    }
                }
            }
            ToolButton {
                icon.name: "application-menu"
            }
        }
    }
    property var currentFolders: ["/"]
    onCurrentFoldersChanged: {
        if(currentFolders.length==0){
            currentFolders.push("/");
        }
    }


    SystemPalette {
        id: systemPalette
    }

    ProgressPopup {
        id: popup
        focus: true
        height: 75
    }





    Pane{
        padding: 0
        z:0
        background: Rectangle {
            color: systemPalette.alternateBase
        }
        anchors.fill: parent

        PackageDropArea {
            id: dragArea
            anchors.fill: parent
            z: 100
            enabled: currentFolders.length==3
            onDropped: {
                let currentPendings = [];
                // Ensure at least one file is supported before accepted the drag
                for(var i = 0; i < drop.urls.length; i++) {
                    if(drop.urls[i].endsWith("pkg.tar.zst")) {
                        currentPendings.push(drop.urls[i])
                    }
                }

                if(currentPendings.length === 0) {
                    drop.accepted = false;
                    return false;
                }
                pendingList = pendingList.concat(currentPendings);
                if(progress.value===100){
                    startUpload();
                }

            }
        }

        RubberbandContainer {
            id: rubberbandContainer
            anchors.fill: parent
            z: 0

            onWheel: {
                if(fileGrid.contentHeight<fileGrid.height){
                    return;
                }

                if(fileGrid.contentY-wheel.angleDelta.y < 0){
                    fileGrid.contentY = 0;
                    return;
                }
                if(fileGrid.contentY+fileGrid.height-wheel.angleDelta.y > fileGrid.contentHeight){
                    fileGrid.contentY = fileGrid.contentHeight-fileGrid.height;
                    return;
                }

                fileGrid.contentY-=wheel.angleDelta.y;
            }



        }



        GridView {
            clip: true

            ScrollBar.vertical: mainScroll
            id: fileGrid
            boundsBehavior: Flickable.StopAtBounds
            anchors.centerIn: parent
            height: parent.height
            width: parent.width-25
            model: FsService.parsePath(currentFolders)
            cellHeight: 100
            cellWidth: 120
            interactive: false
            z:5
            delegate: ToolButton {
                z:10
                checkable: true
                checked: selected.includes(modelData)
                height: 104
                width: 114
                down: area.containsPress
                ToolTip.visible: area.containsMouse
                ToolTip.delay: 600
                ToolTip.text: modelData
                ColumnLayout{

                    anchors.margins: 5
                    anchors.fill: parent
                    Image {
                        Layout.preferredHeight: 64
                        Layout.preferredWidth: 64
                        Layout.alignment: Qt.AlignHCenter
                        id: name
                        sourceSize.height: 64
                        sourceSize.width: 64
                        source: {
                            if(currentFolders.length==3){
                                if(basename(modelData).endsWith(".sig")){
                                    return "file:///usr/share/icons/breeze/mimetypes/64/application-pgp-signature.svg";
                                } else {
                                    return "file:///usr/share/icons/breeze/mimetypes/64/package-x-generic.svg";
                                }
                            }

                            return "file:///usr/share/icons/breeze/places/64/folder.svg"
                        }
                    }
                    Label{
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.WrapAtWordBoundaryOrAnywhere
                        elide: Text.ElideRight
                        text: modelData
                        font.pointSize: 8
                        maximumLineCount: 2
                    }
                }
                MouseArea{
                    hoverEnabled: true
                    id: area
                    z:30
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    onClicked: {

                        if(currentFolders.length>=3 ){
                            if(mouse.button == Qt.RightButton){
                                contextMenu.open();
                            } else if (!selected.includes(modelData)) {
                                selected.push(modelData);
                                selectedChanged();
                            } else {
                                selected = selected.filter(item => item !== modelData);
                            }


                            return;
                        }
                        selected = {};

                        currentFolders.push(modelData);
                        currentFoldersChanged();

                    }
                }
                Menu {
                    width: parent.width
                    y: parent.height-height
                    id: contextMenu

                    MenuItem {
                        text: "Remove"
                        onTriggered: {
                            let v = FsService.removeFile(currentFolders[1],currentFolders[2], modelData);
                            if(v){
                                currentFoldersChanged();
                            }
                        }
                    }
                }

            }
        }

    }
    ScrollBar {
        id: mainScroll
        anchors.right: parent.right
        anchors.top:parent.top
        anchors.bottom: parent.bottom
    }
}
