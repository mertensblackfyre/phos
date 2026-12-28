pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Phos

ScrollView {
    id: root
    required property Vault vault
    property string path: ""
    property bool dirty: false
    property bool loading: false

    opacity: StackLayout.isCurrentItem ? 1.0 : 0.0
    Behavior on opacity {
        NumberAnimation {
            duration: 160
            easing.type: Easing.OutCubic
        }
    }

    ScrollBar.vertical: ScrollBar {
        id: vbar
        policy: ScrollBar.AsNeeded
        contentItem: Rectangle {
            implicitWidth: 6
            radius: 3
            color: vbar.pressed ? ThemeManager.textMuted : ThemeManager.border
            opacity: vbar.active ? 0.9 : 0.4
            Behavior on opacity { NumberAnimation { duration: 150 } }
        }
    }

    function save() {
        saveTimer.stop()
        if (!path || !dirty)
            return true
        if (!vault.write(path, area.text)) {
            console.warn("Could not save", path)
            return false
        }
        dirty = false
        return true
    }

    function open(newPath) {
        if (newPath === path)
            return true
        if (!save())
            return false
        const content = vault.read(newPath)
        if (content === undefined) {
            console.warn("Could not open", newPath)
            return false
        }
        loading = true
        area.text = content
        loading = false
        path = newPath
        dirty = false
        area.forceActiveFocus()
        return true
    }

    Timer {
        id: saveTimer
        interval: 1000
        onTriggered: root.save()
    }

    TextArea {
        id: area
        readOnly: root.path === ""
        textFormat: TextEdit.PlainText
        wrapMode: TextEdit.Wrap
        color: ThemeManager.text
        selectionColor: ThemeManager.selection
        selectedTextColor: ThemeManager.selectionText
        font.family: "SF Pro Text"
        font.pixelSize: ThemeManager.editorFontSize
        leftPadding: Math.max(48, (width - 720) / 2)
        rightPadding: leftPadding
        topPadding: 32
        bottomPadding: 56
        placeholderText: "Start writing..."
        placeholderTextColor: ThemeManager.textDim
        background: null

        Behavior on color { ColorAnimation { duration: 200 } }
        Behavior on placeholderTextColor { ColorAnimation { duration: 200 } }

        onTextChanged: {
            if (!root.loading && root.path !== "") {
                root.dirty = true
                saveTimer.restart()
            }
        }
    }
}
