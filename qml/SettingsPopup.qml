pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Phos

Popup {
    id: root
    required property Vault vault
    signal openThemePicker()

    anchors.centerIn: Overlay.overlay
    width: 380
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    padding: 20

    onOpened: contentItem.forceActiveFocus()

    Shortcut {
        sequence: "Escape"
        enabled: root.opened
        onActivated: root.close()
    }

    enter: Transition {
        ParallelAnimation {
            NumberAnimation {
                property: "opacity"
                from: 0.0
                to: 1.0
                duration: 160
                easing.type: Easing.OutCubic
            }
            NumberAnimation {
                property: "scale"
                from: 0.94
                to: 1.0
                duration: 180
                easing.type: Easing.OutCubic
            }
        }
    }

    exit: Transition {
        ParallelAnimation {
            NumberAnimation {
                property: "opacity"
                from: 1.0
                to: 0.0
                duration: 120
                easing.type: Easing.InCubic
            }
            NumberAnimation {
                property: "scale"
                from: 1.0
                to: 0.96
                duration: 120
                easing.type: Easing.InCubic
            }
        }
    }

    Overlay.modal: Rectangle {
        color: "#80000000"
    }

    background: Rectangle {
        radius: 12
        color: ThemeManager.surface
        border.color: ThemeManager.border
        border.width: 1

        Behavior on color { ColorAnimation { duration: 200 } }
        Behavior on border.color { ColorAnimation { duration: 200 } }
    }

    component StepButton: Button {
        id: btn
        implicitWidth: 28
        implicitHeight: 28
        scale: btn.pressed ? 0.92 : 1.0

        Behavior on scale { NumberAnimation { duration: 100; easing.type: Easing.OutCubic } }

        contentItem: Text {
            text: btn.text
            color: ThemeManager.text
            font.family: "SF Pro Text"
            font.pixelSize: 14
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
        background: Rectangle {
            radius: 5
            color: btn.hovered ? ThemeManager.surfaceHover : ThemeManager.background
            border.color: ThemeManager.border
            border.width: 1
            Behavior on color { ColorAnimation { duration: 120 } }
        }
    }

    contentItem: ColumnLayout {
        spacing: 16

        RowLayout {
            Layout.fillWidth: true
            Text {
                text: "Settings"
                color: ThemeManager.text
                font.family: "SF Pro Text"
                font.pixelSize: 16
                font.weight: Font.DemiBold
                Layout.fillWidth: true
            }
            Text {
                text: "Esc"
                color: ThemeManager.textDim
                font.family: "SF Pro Text"
                font.pixelSize: 11
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: ThemeManager.border
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 2
                Text {
                    text: "Theme"
                    color: ThemeManager.text
                    font.family: "SF Pro Text"
                    font.pixelSize: 13
                }
                Text {
                    text: ThemeManager.currentTheme
                    color: ThemeManager.textMuted
                    font.family: "SF Pro Text"
                    font.pixelSize: 12
                }
            }

            Button {
                id: changeThemeBtn
                text: "Change"
                scale: changeThemeBtn.pressed ? 0.95 : 1.0
                onClicked: {
                    root.close()
                    root.openThemePicker()
                }
                Behavior on scale { NumberAnimation { duration: 100 } }

                contentItem: Text {
                    text: changeThemeBtn.text
                    color: ThemeManager.text
                    font.family: "SF Pro Text"
                    font.pixelSize: 12
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    implicitWidth: 74
                    implicitHeight: 28
                    radius: 5
                    color: changeThemeBtn.hovered ? ThemeManager.surfaceHover : ThemeManager.background
                    border.color: changeThemeBtn.hovered ? ThemeManager.accent : ThemeManager.border
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 120 } }
                    Behavior on border.color { ColorAnimation { duration: 120 } }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 2
                Text {
                    text: "Editor font size"
                    color: ThemeManager.text
                    font.family: "SF Pro Text"
                    font.pixelSize: 13
                }
                Text {
                    text: "Adjust note text size (12–28 px)"
                    color: ThemeManager.textMuted
                    font.family: "SF Pro Text"
                    font.pixelSize: 12
                }
            }

            RowLayout {
                spacing: 6
                StepButton {
                    text: "−"
                    onClicked: ThemeManager.editorFontSize = ThemeManager.editorFontSize - 1
                }
                Text {
                    text: ThemeManager.editorFontSize + " px"
                    color: ThemeManager.text
                    font.family: "SF Pro Text"
                    font.pixelSize: 12
                    horizontalAlignment: Text.AlignHCenter
                    Layout.preferredWidth: 40
                }
                StepButton {
                    text: "+"
                    onClicked: ThemeManager.editorFontSize = ThemeManager.editorFontSize + 1
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 2
                Text {
                    text: "Vim mode"
                    color: ThemeManager.text
                    font.family: "SF Pro Text"
                    font.pixelSize: 13
                }
                Text {
                    text: "Modal editing (Normal, Insert, Visual)"
                    color: ThemeManager.textMuted
                    font.family: "SF Pro Text"
                    font.pixelSize: 12
                }
            }

            Button {
                id: vimToggleBtn
                text: ThemeManager.vimMode ? "On" : "Off"
                scale: vimToggleBtn.pressed ? 0.95 : 1.0
                onClicked: ThemeManager.vimMode = !ThemeManager.vimMode
                Behavior on scale { NumberAnimation { duration: 100 } }

                contentItem: Text {
                    text: vimToggleBtn.text
                    color: ThemeManager.vimMode ? ThemeManager.background : ThemeManager.text
                    font.family: "SF Pro Text"
                    font.pixelSize: 12
                    font.weight: Font.Medium
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                background: Rectangle {
                    implicitWidth: 56
                    implicitHeight: 28
                    radius: 5
                    color: ThemeManager.vimMode ? ThemeManager.accent
                         : (vimToggleBtn.hovered ? ThemeManager.surfaceHover : ThemeManager.background)
                    border.color: ThemeManager.vimMode ? ThemeManager.accent : ThemeManager.border
                    border.width: 1
                    Behavior on color { ColorAnimation { duration: 150 } }
                    Behavior on border.color { ColorAnimation { duration: 150 } }
                }
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: ThemeManager.border
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 4
            Text {
                text: "Vault: " + root.vault.vaultName
                color: ThemeManager.text
                font.family: "SF Pro Text"
                font.pixelSize: 12
                font.weight: Font.Medium
            }
            Text {
                text: root.vault.vaultPath
                color: ThemeManager.textDim
                font.family: "SF Pro Text"
                font.pixelSize: 11
                elide: Text.ElideMiddle
                Layout.fillWidth: true
            }
        }
    }
}
