pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Phos

Rectangle {
    id: root
    required property Vault vault
    property int currentIndex: -1
    signal newNoteRequested()

    color: ThemeManager.background
    Behavior on color { ColorAnimation { duration: 200 } }

    ListModel { id: files }

    function openFile(path) {
        if (!path || vault.isDir(path))
            return
        for (let i = 0; i < files.count; ++i) {
            if (files.get(i).filePath === path) {
                root.currentIndex = i
                tabList.positionViewAtIndex(i, ListView.Contain)
                return
            }
        }
        if (vault.read(path) === undefined)
            return
        files.append({ filePath: path })
        root.currentIndex = files.count - 1
        tabList.positionViewAtIndex(root.currentIndex, ListView.Contain)
    }

    function closeTab(index) {
        if (index < 0 || index >= files.count)
            return true
        if (index < editors.count) {
            const editor = editors.itemAt(index) as Editor
            if (editor && !editor.save())
                return false
        }
        let next = root.currentIndex
        if (index < next)
            --next
        files.remove(index)
        root.currentIndex = files.count > 0 ? Math.max(0, Math.min(next, files.count - 1)) : -1
        return true
    }

    function closeCurrent() {
        if (root.currentIndex >= 0)
            return closeTab(root.currentIndex)
        return true
    }

    function closeUnder(path) {
        for (let i = files.count - 1; i >= 0; --i) {
            const openPath = files.get(i).filePath
            if ((openPath === path || openPath.startsWith(path + "/")) && !closeTab(i))
                return false
        }
        return true
    }

    function saveCurrent() {
        if (root.currentIndex < 0 || root.currentIndex >= editors.count)
            return true
        const editor = editors.itemAt(root.currentIndex) as Editor
        return editor ? editor.save() : true
    }

    function saveAll() {
        let ok = true
        for (let i = 0; i < editors.count; ++i) {
            const editor = editors.itemAt(i) as Editor
            if (editor)
                ok = editor.save() && ok
        }
        return ok
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Item {
            Layout.fillWidth: true
            Layout.preferredHeight: files.count > 0 ? 42 : 0
            visible: Layout.preferredHeight > 0
            clip: true

            Behavior on Layout.preferredHeight {
                NumberAnimation { duration: 160; easing.type: Easing.OutCubic }
            }

            Rectangle {
                anchors.fill: parent
                color: ThemeManager.background
                Behavior on color { ColorAnimation { duration: 200 } }
            }

            ListView {
                id: tabList
                anchors.fill: parent
                anchors.leftMargin: 10
                anchors.rightMargin: 10
                anchors.topMargin: 6
                anchors.bottomMargin: 6
                orientation: ListView.Horizontal
                spacing: 4
                clip: true
                boundsBehavior: Flickable.StopAtBounds
                model: files

                delegate: ItemDelegate {
                    id: tab
                    required property int index
                    required property string filePath
                    readonly property bool isCurrent: root.currentIndex === tab.index
                    readonly property Editor editorItem: (tab.index >= 0 && tab.index < editors.count)
                                                       ? (editors.itemAt(tab.index) as Editor)
                                                       : null
                    readonly property bool isDirty: editorItem ? editorItem.dirty : false

                    width: 164
                    height: 30
                    padding: 0
                    leftPadding: 10
                    rightPadding: 6
                    opacity: 0.0

                    Component.onCompleted: opacity = 1.0
                    Behavior on opacity {
                        NumberAnimation { duration: 160; easing.type: Easing.OutCubic }
                    }

                    onClicked: root.currentIndex = tab.index

                    background: Rectangle {
                        radius: 7
                        color: tab.isCurrent ? ThemeManager.surfaceActive
                             : tab.hovered ? ThemeManager.surfaceHover : "transparent"

                        Behavior on color { ColorAnimation { duration: 150 } }
                    }

                    contentItem: RowLayout {
                        spacing: 6

                        Rectangle {
                            implicitWidth: 6
                            implicitHeight: 6
                            radius: 3
                            color: ThemeManager.accent
                            visible: opacity > 0
                            opacity: tab.isDirty ? 1.0 : 0.0
                            scale: tab.isDirty ? 1.0 : 0.3

                            Behavior on opacity { NumberAnimation { duration: 150 } }
                            Behavior on scale { NumberAnimation { duration: 150; easing.type: Easing.OutBack } }
                            Behavior on color { ColorAnimation { duration: 200 } }
                        }

                        Text {
                            Layout.fillWidth: true
                            text: tab.filePath.split("/").pop().replace(/\.md$/, "")
                            color: tab.isCurrent ? ThemeManager.text : ThemeManager.textMuted
                            font.family: "SF Pro Text"
                            font.pixelSize: 13
                            elide: Text.ElideRight
                            verticalAlignment: Text.AlignVCenter

                            Behavior on color { ColorAnimation { duration: 150 } }
                        }

                        ToolButton {
                            id: closeButton
                            implicitWidth: 20
                            implicitHeight: 20
                            opacity: (tab.hovered || tab.isCurrent || closeButton.hovered) ? 1.0 : 0.0
                            onClicked: root.closeTab(tab.index)

                            Behavior on opacity { NumberAnimation { duration: 120 } }

                            contentItem: Text {
                                text: "×"
                                color: closeButton.hovered ? ThemeManager.text : ThemeManager.textMuted
                                horizontalAlignment: Text.AlignHCenter
                                verticalAlignment: Text.AlignVCenter
                                Behavior on color { ColorAnimation { duration: 120 } }
                            }
                            background: Rectangle {
                                radius: 4
                                color: closeButton.hovered ? ThemeManager.surfaceActive : "transparent"
                                Behavior on color { ColorAnimation { duration: 120 } }
                            }
                        }
                    }
                }
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            StackLayout {
                anchors.fill: parent
                currentIndex: Math.max(0, Math.min(root.currentIndex, files.count - 1))
                visible: files.count > 0

                Repeater {
                    id: editors
                    model: files

                    Editor {
                        required property string filePath
                        vault: root.vault
                        Component.onCompleted: open(filePath)
                    }
                }
            }

            ColumnLayout {
                anchors.centerIn: parent
                spacing: 12
                visible: opacity > 0
                opacity: files.count === 0 ? 1.0 : 0.0

                Behavior on opacity {
                    NumberAnimation { duration: 200; easing.type: Easing.OutCubic }
                }

                Text {
                    Layout.alignment: Qt.AlignHCenter
                    text: "phos"
                    color: ThemeManager.text
                    font.family: "SF Pro Text"
                    font.pixelSize: 22
                    font.weight: Font.DemiBold
                    opacity: 0.85
                    Behavior on color { ColorAnimation { duration: 200 } }
                }

                Text {
                    Layout.alignment: Qt.AlignHCenter
                    text: "Select a note or create a new one"
                    color: ThemeManager.textDim
                    font.family: "SF Pro Text"
                    font.pixelSize: 13
                    Behavior on color { ColorAnimation { duration: 200 } }
                }

                Button {
                    id: newNoteBtn
                    Layout.alignment: Qt.AlignHCenter
                    Layout.topMargin: 4
                    text: "New note"
                    scale: newNoteBtn.pressed ? 0.96 : 1.0
                    onClicked: root.newNoteRequested()

                    Behavior on scale { NumberAnimation { duration: 100; easing.type: Easing.OutCubic } }

                    contentItem: Text {
                        text: newNoteBtn.text
                        color: ThemeManager.text
                        font.family: "SF Pro Text"
                        font.pixelSize: 13
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                        Behavior on color { ColorAnimation { duration: 200 } }
                    }
                    background: Rectangle {
                        implicitWidth: 112
                        implicitHeight: 32
                        radius: 6
                        color: newNoteBtn.hovered ? ThemeManager.surfaceHover : ThemeManager.surface
                        border.color: newNoteBtn.hovered ? ThemeManager.accent : ThemeManager.border
                        border.width: 1
                        Behavior on color { ColorAnimation { duration: 150 } }
                        Behavior on border.color { ColorAnimation { duration: 150 } }
                    }
                }
            }
        }
    }
}
