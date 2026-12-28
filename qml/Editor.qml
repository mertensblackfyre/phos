pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Phos

Item {
    id: root
    required property Vault vault
    property string path: ""
    property bool dirty: false
    property bool loading: false

    property string vimState: "NORMAL"
    property string pendingOp: ""
    property int visualAnchor: 0

    readonly property string currentLineText: {
        if (root.path === "" || !area.activeFocus)
            return ""
        const s = lineStart(area.cursorPosition)
        const e = lineEnd(area.cursorPosition)
        return area.text.slice(s, e)
    }

    opacity: StackLayout.isCurrentItem ? 1.0 : 0.0
    Behavior on opacity {
        NumberAnimation {
            duration: 160
            easing.type: Easing.OutCubic
        }
    }

    Connections {
        target: ThemeManager
        function onVimModeChanged() {
            root.vimState = "NORMAL"
            root.pendingOp = ""
            area.deselect()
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
        vimState = "NORMAL"
        pendingOp = ""
        area.forceActiveFocus()
        return true
    }

    function lineStart(pos) {
        const idx = area.text.lastIndexOf("\n", Math.max(0, pos - 1))
        return idx === -1 ? 0 : idx + 1
    }

    function lineEnd(pos) {
        const idx = area.text.indexOf("\n", pos)
        return idx === -1 ? area.length : idx
    }

    function moveVertical(delta) {
        const pos = area.cursorPosition
        const start = lineStart(pos)
        const col = pos - start
        if (delta < 0) {
            if (start === 0)
                return
            const prevEnd = start - 1
            const prevStart = lineStart(prevEnd)
            area.cursorPosition = Math.min(prevStart + col, prevEnd)
        } else {
            const end = lineEnd(pos)
            if (end >= area.length)
                return
            const nextStart = end + 1
            const nextEnd = lineEnd(nextStart)
            area.cursorPosition = Math.min(nextStart + col, nextEnd)
        }
    }

    function nextWordPos(pos) {
        const t = area.text
        let i = pos
        while (i < t.length && !/\s/.test(t[i])) ++i
        while (i < t.length && /\s/.test(t[i])) ++i
        return Math.min(i, t.length)
    }

    function prevWordPos(pos) {
        const t = area.text
        let i = Math.max(0, pos - 1)
        while (i > 0 && /\s/.test(t[i])) --i
        while (i > 0 && !/\s/.test(t[i - 1])) --i
        return i
    }

    function wordEndPos(pos) {
        const t = area.text
        let i = Math.min(t.length - 1, pos + 1)
        while (i < t.length && /\s/.test(t[i])) ++i
        while (i + 1 < t.length && !/\s/.test(t[i + 1])) ++i
        return Math.max(0, Math.min(i, t.length))
    }

    function applyMotion(key) {
        const pos = area.cursorPosition
        if (key === Qt.Key_H || key === Qt.Key_Left)
            area.cursorPosition = Math.max(0, pos - 1)
        else if (key === Qt.Key_L || key === Qt.Key_Right)
            area.cursorPosition = Math.min(area.length, pos + 1)
        else if (key === Qt.Key_J || key === Qt.Key_Down)
            moveVertical(1)
        else if (key === Qt.Key_K || key === Qt.Key_Up)
            moveVertical(-1)
        else if (key === Qt.Key_0 || key === Qt.Key_Home)
            area.cursorPosition = lineStart(pos)
        else if (key === Qt.Key_AsciiCircum) {
            const s = lineStart(pos)
            const e = lineEnd(pos)
            let p = s
            while (p < e && (area.text[p] === " " || area.text[p] === "\t")) ++p
            area.cursorPosition = p
        } else if (key === Qt.Key_Dollar || key === Qt.Key_End)
            area.cursorPosition = lineEnd(pos)
        else if (key === Qt.Key_W)
            area.cursorPosition = nextWordPos(pos)
        else if (key === Qt.Key_B)
            area.cursorPosition = prevWordPos(pos)
        else if (key === Qt.Key_E)
            area.cursorPosition = wordEndPos(pos)
    }

    function handleVimKey(event) {
        if (!ThemeManager.vimMode || area.readOnly)
            return false

        const ctrl = (event.modifiers & Qt.ControlModifier) !== 0
        const shift = (event.modifiers & Qt.ShiftModifier) !== 0

        if (ctrl && event.key !== Qt.Key_R && event.key !== Qt.Key_BracketLeft)
            return false

        if (vimState === "INSERT") {
            if (event.key === Qt.Key_Escape || (ctrl && event.key === Qt.Key_BracketLeft)) {
                vimState = "NORMAL"
                pendingOp = ""
                const s = lineStart(area.cursorPosition)
                if (area.cursorPosition > s)
                    area.cursorPosition = area.cursorPosition - 1
                event.accepted = true
                return true
            }
            return false
        }

        if (vimState === "VISUAL") {
            if (event.key === Qt.Key_Escape || event.key === Qt.Key_V) {
                vimState = "NORMAL"
                area.deselect()
                event.accepted = true
                return true
            }
            if (event.key === Qt.Key_D || event.key === Qt.Key_X) {
                area.cut()
                vimState = "NORMAL"
                event.accepted = true
                return true
            }
            if (event.key === Qt.Key_Y) {
                area.copy()
                area.deselect()
                vimState = "NORMAL"
                event.accepted = true
                return true
            }
            if (event.key === Qt.Key_C) {
                area.cut()
                vimState = "INSERT"
                event.accepted = true
                return true
            }
            if (event.key === Qt.Key_G && shift) {
                area.cursorPosition = area.length
                area.select(visualAnchor, area.cursorPosition)
                event.accepted = true
                return true
            }
            applyMotion(event.key)
            area.select(visualAnchor, area.cursorPosition)
            event.accepted = true
            return true
        }

        // NORMAL mode
        const pos = area.cursorPosition
        if (event.key === Qt.Key_Escape) {
            pendingOp = ""
            area.deselect()
            event.accepted = true
            return true
        }

        if (pendingOp === "g") {
            pendingOp = ""
            if (event.key === Qt.Key_G && !shift)
                area.cursorPosition = 0
            event.accepted = true
            return true
        }

        if (pendingOp === "d" || pendingOp === "y" || pendingOp === "c") {
            const op = pendingOp
            pendingOp = ""
            const s = lineStart(pos)
            const e = lineEnd(pos)
            if ((op === "d" && event.key === Qt.Key_D) ||
                (op === "y" && event.key === Qt.Key_Y) ||
                (op === "c" && event.key === Qt.Key_C)) {
                const delEnd = (op !== "c" && e < area.length) ? e + 1 : e
                area.select(s, delEnd)
                if (op === "y") {
                    area.copy()
                    area.deselect()
                } else {
                    area.cut()
                    if (op === "c")
                        vimState = "INSERT"
                }
            } else if (event.key === Qt.Key_W) {
                area.select(pos, nextWordPos(pos))
                if (op === "y") { area.copy(); area.deselect() }
                else { area.cut(); if (op === "c") vimState = "INSERT" }
            } else if (event.key === Qt.Key_Dollar) {
                area.select(pos, e)
                if (op === "y") { area.copy(); area.deselect() }
                else { area.cut(); if (op === "c") vimState = "INSERT" }
            }
            event.accepted = true
            return true
        }

        if (ctrl && event.key === Qt.Key_R) {
            area.redo()
            event.accepted = true
            return true
        }

        switch (event.key) {
        case Qt.Key_I:
            if (shift) {
                let p = lineStart(pos)
                const e = lineEnd(pos)
                while (p < e && (area.text[p] === " " || area.text[p] === "\t")) ++p
                area.cursorPosition = p
            }
            vimState = "INSERT"
            break
        case Qt.Key_A:
            if (shift)
                area.cursorPosition = lineEnd(pos)
            else if (pos < lineEnd(pos))
                area.cursorPosition = pos + 1
            vimState = "INSERT"
            break
        case Qt.Key_O:
            if (shift) {
                const s = lineStart(pos)
                area.insert(s, "\n")
                area.cursorPosition = s
            } else {
                const e = lineEnd(pos)
                area.insert(e, "\n")
                area.cursorPosition = e + 1
            }
            vimState = "INSERT"
            break
        case Qt.Key_V:
            visualAnchor = pos
            vimState = "VISUAL"
            break
        case Qt.Key_X:
            if (pos < lineEnd(pos)) {
                area.select(pos, pos + 1)
                area.cut()
            }
            break
        case Qt.Key_D:
            if (shift) {
                area.select(pos, lineEnd(pos))
                area.cut()
            } else {
                pendingOp = "d"
            }
            break
        case Qt.Key_C:
            if (shift) {
                area.select(pos, lineEnd(pos))
                area.cut()
                vimState = "INSERT"
            } else {
                pendingOp = "c"
            }
            break
        case Qt.Key_Y:
            pendingOp = "y"
            break
        case Qt.Key_P:
            if (!shift && pos < lineEnd(pos))
                area.cursorPosition = pos + 1
            area.paste()
            break
        case Qt.Key_U:
            area.undo()
            break
        case Qt.Key_G:
            if (shift)
                area.cursorPosition = area.length
            else
                pendingOp = "g"
            break
        default:
            applyMotion(event.key)
            break
        }

        event.accepted = true
        return true
    }

    Timer {
        id: saveTimer
        interval: 1000
        onTriggered: root.save()
    }

    Component.onDestruction: saveTimer.stop()

    ScrollView {
        id: scrollView
        anchors.fill: parent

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

            Keys.onPressed: event => root.handleVimKey(event)

            cursorDelegate: Rectangle {
                id: cursorRect
                readonly property bool isBlock: ThemeManager.vimMode && root.vimState !== "INSERT"
                width: isBlock ? 9 : 2
                radius: isBlock ? 2 : 1
                color: ThemeManager.accent
                visible: area.activeFocus && !area.readOnly

                Connections {
                    target: area
                    function onCursorPositionChanged() {
                        if (cursorRect.visible)
                            blinkAnim.restart()
                    }
                }

                SequentialAnimation {
                    id: blinkAnim
                    running: cursorRect.visible
                    loops: Animation.Infinite
                    PropertyAction {
                        target: cursorRect
                        property: "opacity"
                        value: cursorRect.isBlock ? 0.55 : 1.0
                    }
                    PauseAnimation { duration: 530 }
                    NumberAnimation {
                        target: cursorRect
                        property: "opacity"
                        to: 0.0
                        duration: 100
                    }
                    PauseAnimation { duration: 400 }
                }
            }

            Behavior on color { ColorAnimation { duration: 200 } }
            Behavior on placeholderTextColor { ColorAnimation { duration: 200 } }

            onTextChanged: {
                if (!root.loading && root.path !== "") {
                    root.dirty = true
                    saveTimer.restart()
                }
            }

            MarkdownHighlighter {
                document: area.textDocument
                cursorPosition: area.activeFocus ? area.cursorPosition : -1
                baseFontSize: ThemeManager.editorFontSize
                textColor: ThemeManager.text
                mutedColor: ThemeManager.textMuted
                dimColor: ThemeManager.textDim
                accentColor: ThemeManager.accent
                codeBgColor: ThemeManager.surfaceActive
                borderColor: ThemeManager.border
            }

            Rectangle {
                id: mathCallout
                readonly property bool hasLineMath: LatexRenderer.hasMath(root.currentLineText)
                visible: opacity > 0
                opacity: hasLineMath ? 1.0 : 0.0
                x: Math.max(area.leftPadding, Math.min(area.cursorRectangle.x, area.width - width - area.rightPadding))
                y: area.cursorRectangle.y + area.cursorRectangle.height + 6
                width: Math.min(520, mathCalloutText.implicitWidth + 20)
                height: mathCalloutText.implicitHeight + 14
                radius: 7
                color: ThemeManager.surface
                border.color: ThemeManager.border
                border.width: 1
                z: 10

                Behavior on opacity { NumberAnimation { duration: 120 } }

                Text {
                    id: mathCalloutText
                    anchors.centerIn: parent
                    width: Math.min(500, implicitWidth)
                    textFormat: Text.RichText
                    wrapMode: Text.WordWrap
                    text: mathCallout.hasLineMath ? LatexRenderer.renderBlocksHtml(root.currentLineText) : ""
                    color: ThemeManager.text
                    font.family: "SF Pro Text"
                    font.pixelSize: Math.max(13, ThemeManager.editorFontSize - 1)
                }
            }
        }
    }

    Rectangle {
        visible: ThemeManager.vimMode && root.path !== ""
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 12
        implicitWidth: vimLabel.implicitWidth + 16
        implicitHeight: 24
        radius: 6
        color: ThemeManager.surface
        border.color: ThemeManager.border
        border.width: 1

        Text {
            id: vimLabel
            anchors.centerIn: parent
            text: root.pendingOp ? (root.vimState + " (" + root.pendingOp + ")") : root.vimState
            color: root.vimState === "INSERT" ? ThemeManager.accent : ThemeManager.textMuted
            font.family: "SF Pro Text"
            font.pixelSize: 11
            font.weight: Font.Medium
        }
    }
}
