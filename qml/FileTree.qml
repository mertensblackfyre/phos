pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Phos

Rectangle {
    id: root
    required property Vault vault
    required property var closeTabs
    signal fileSelected(string path)
    signal themePickerRequested()
    signal settingsRequested()

    color: ThemeManager.surface
    Behavior on color { ColorAnimation { duration: 200 } }

    property string targetPath: ""

    Menu {
        id: contextMenu

        background: Rectangle {
            implicitWidth: 160
            radius: 6
            color: ThemeManager.surface
            border.color: ThemeManager.border
            border.width: 1
        }

        MenuItem {
            text: "New note"
            visible: root.vault.isDir(root.targetPath)
            height: visible ? implicitHeight : 0
            onTriggered: {
                const path = root.vault.createNote(root.targetPath)
                if (path)
                    root.fileSelected(path)
            }
        }
        MenuItem {
            text: "New folder"
            visible: root.vault.isDir(root.targetPath)
            height: visible ? implicitHeight : 0
            onTriggered: root.vault.createFolder(root.targetPath)
        }
        MenuItem {
            text: "Rename"
            onTriggered: {
                nameField.text = root.targetPath.split("/").pop().replace(/\.md$/, "")
                renameDialog.open()
            }
        }
        MenuItem {
            text: "Move to trash"
            onTriggered: {
                if (root.closeTabs(root.targetPath) && !root.vault.trash(root.targetPath))
                    console.warn("Could not trash", root.targetPath)
            }
        }
    }

    Dialog {
        id: renameDialog
        title: "Rename"
        anchors.centerIn: Overlay.overlay
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        enter: Transition {
            ParallelAnimation {
                NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 150; easing.type: Easing.OutCubic }
                NumberAnimation { property: "scale"; from: 0.94; to: 1.0; duration: 160; easing.type: Easing.OutCubic }
            }
        }
        exit: Transition {
            ParallelAnimation {
                NumberAnimation { property: "opacity"; from: 1; to: 0; duration: 110; easing.type: Easing.InCubic }
                NumberAnimation { property: "scale"; from: 1.0; to: 0.96; duration: 110; easing.type: Easing.InCubic }
            }
        }

        background: Rectangle {
            radius: 8
            color: ThemeManager.surface
            border.color: ThemeManager.border
            border.width: 1
        }

        TextField {
            id: nameField
            implicitWidth: 260
            color: ThemeManager.text
            selectionColor: ThemeManager.selection
            selectedTextColor: ThemeManager.selectionText
            background: Rectangle {
                radius: 4
                color: ThemeManager.background
                border.color: nameField.activeFocus ? ThemeManager.accent : ThemeManager.border
                border.width: 1
                Behavior on border.color { ColorAnimation { duration: 150 } }
            }
            onAccepted: renameDialog.accept()
        }

        onOpened: {
            nameField.forceActiveFocus()
            nameField.selectAll()
        }
        onAccepted: {
            if (root.closeTabs(root.targetPath) && !root.vault.rename(root.targetPath, nameField.text))
                console.warn("Could not rename", root.targetPath)
        }
    }

    component IconButton: ToolButton {
        id: button
        required property string tip
        implicitWidth: 28
        implicitHeight: 28
        icon.width: 16
        icon.height: 16
        icon.color: button.hovered ? ThemeManager.text : ThemeManager.textMuted
        scale: button.pressed ? 0.90 : (button.hovered ? 1.05 : 1.0)
        ToolTip.visible: hovered
        ToolTip.text: tip
        ToolTip.delay: 500

        Behavior on icon.color { ColorAnimation { duration: 150 } }
        Behavior on scale { NumberAnimation { duration: 120; easing.type: Easing.OutCubic } }

        background: Rectangle {
            radius: 4
            color: button.hovered ? ThemeManager.surfaceHover : "transparent"
            Behavior on color { ColorAnimation { duration: 150 } }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: 42

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 10
                anchors.rightMargin: 10
                spacing: 4

                IconButton {
                    tip: "New note (Ctrl+N)"
                    icon.source: "../assets/icons/square-pen.svg"
                    onClicked: {
                        const path = root.vault.createNote()
                        if (path)
                            root.fileSelected(path)
                    }
                }
                IconButton {
                    tip: "New folder"
                    icon.source: "../assets/icons/folder-plus.svg"
                    onClicked: root.vault.createFolder()
                }
                Item { Layout.fillWidth: true }
                IconButton {
                    tip: "Collapse all"
                    icon.source: "../assets/icons/chevrons-down-up.svg"
                    onClicked: {
                        for (let r = tree.rows - 1; r >= 0; --r)
                            tree.collapseRecursively(r)
                    }
                }
                IconButton {
                    tip: "Themes (Ctrl+Shift+T)"
                    icon.source: "../assets/icons/palette.svg"
                    onClicked: root.themePickerRequested()
                }
            }
        }

        TreeView {
            id: tree
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: 6
            clip: true
            model: root.vault.model
            rootIndex: root.vault.rootIndex
            columnWidthProvider: column => column === 0 ? width : 0
            onWidthChanged: forceLayout()

            delegate: TreeViewDelegate {
                id: item
                required property string fileName
                required property string filePath
                readonly property bool isDirectory: root.vault.isDir(filePath)

                TapHandler {
                    acceptedButtons: Qt.RightButton
                    onTapped: {
                        root.targetPath = item.filePath
                        contextMenu.popup()
                    }
                }

                implicitWidth: tree.width
                implicitHeight: 30
                indentation: 14

                indicator: Text {
                    x: item.leftMargin + item.depth * item.indentation
                    anchors.verticalCenter: parent.verticalCenter
                    visible: item.isTreeNode && item.isDirectory
                    text: "▸"
                    font.pixelSize: 11
                    color: ThemeManager.textMuted
                    rotation: item.expanded ? 90 : 0

                    Behavior on rotation { NumberAnimation { duration: 160; easing.type: Easing.OutCubic } }
                    Behavior on color { ColorAnimation { duration: 200 } }
                }

                contentItem: RowLayout {
                    spacing: 6

                    ToolButton {
                        visible: item.isDirectory
                        enabled: false
                        padding: 0
                        background: null
                        implicitWidth: 16
                        implicitHeight: 16
                        Layout.alignment: Qt.AlignVCenter
                        icon.source: item.expanded
                                   ? "../assets/icons/folder-open.svg"
                                   : "../assets/icons/folder.svg"
                        icon.width: 15
                        icon.height: 15
                        icon.color: item.current ? ThemeManager.text : ThemeManager.textMuted
                    }

                    Text {
                        Layout.fillWidth: true
                        text: item.fileName.replace(/\.md$/, "")
                        color: item.current ? ThemeManager.text : ThemeManager.textMuted
                        font.family: "SF Pro Text"
                        font.pixelSize: 13
                        elide: Text.ElideRight
                        verticalAlignment: Text.AlignVCenter

                        Behavior on color { ColorAnimation { duration: 150 } }
                    }
                }

                background: Rectangle {
                    radius: 7
                    color: item.current ? ThemeManager.surfaceActive
                         : item.hovered ? ThemeManager.surfaceHover : "transparent"

                    Behavior on color { ColorAnimation { duration: 140 } }
                }

                onClicked: {
                    if (item.isDirectory)
                        tree.toggleExpanded(item.row)
                    else
                        root.fileSelected(item.filePath)
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            color: ThemeManager.surface
            Behavior on color { ColorAnimation { duration: 200 } }

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                height: 1
                color: ThemeManager.border
                Behavior on color { ColorAnimation { duration: 200 } }
            }

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 12
                anchors.rightMargin: 6
                spacing: 6

                Text {
                    Layout.fillWidth: true
                    text: root.vault.vaultName
                    color: ThemeManager.textMuted
                    font.family: "SF Pro Text"
                    font.pixelSize: 12
                    font.weight: Font.Medium
                    elide: Text.ElideRight
                    Behavior on color { ColorAnimation { duration: 200 } }
                }

                IconButton {
                    tip: "Settings (Ctrl+,)"
                    icon.source: "../assets/icons/settings.svg"
                    onClicked: root.settingsRequested()
                }
            }
        }
    }
}
