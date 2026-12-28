pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Phos

Popup {
    id: root
    anchors.centerIn: Overlay.overlay
    width: 320
    height: Math.min(420, 96 + ThemeManager.availableThemes.length * 44)
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    padding: 16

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

    contentItem: ColumnLayout {
        spacing: 12

        RowLayout {
            Layout.fillWidth: true

            Text {
                text: "Theme"
                color: ThemeManager.text
                font.family: "SF Pro Text"
                font.pixelSize: 15
                font.weight: Font.DemiBold
                Layout.fillWidth: true

                Behavior on color { ColorAnimation { duration: 200 } }
            }

            Text {
                text: "Esc"
                color: ThemeManager.textDim
                font.family: "SF Pro Text"
                font.pixelSize: 11

                Behavior on color { ColorAnimation { duration: 200 } }
            }
        }

        ListView {
            id: themeList
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 4
            model: ThemeManager.availableThemes

            delegate: ItemDelegate {
                id: item
                required property string modelData
                readonly property bool isCurrent: ThemeManager.currentTheme === modelData
                readonly property var preview: ThemeManager.themePreview(modelData)

                width: themeList.width
                height: 40

                onClicked: ThemeManager.currentTheme = modelData

                background: Rectangle {
                    radius: 6
                    color: item.isCurrent ? ThemeManager.surfaceActive
                         : item.hovered ? ThemeManager.surfaceHover : "transparent"
                    border.color: item.isCurrent ? ThemeManager.accent : "transparent"
                    border.width: 1

                    Behavior on color { ColorAnimation { duration: 150 } }
                    Behavior on border.color { ColorAnimation { duration: 150 } }
                }

                contentItem: RowLayout {
                    spacing: 10

                    Row {
                        spacing: 4
                        Repeater {
                            model: [
                                item.preview.background,
                                item.preview.surface,
                                item.preview.accent,
                                item.preview.text
                            ]
                            Rectangle {
                                required property color modelData
                                width: 10
                                height: 10
                                radius: 5
                                color: modelData
                                border.color: ThemeManager.border
                                border.width: 1
                            }
                        }
                    }

                    Text {
                        text: item.modelData
                        color: item.isCurrent ? ThemeManager.text : ThemeManager.textMuted
                        font.family: "SF Pro Text"
                        font.pixelSize: 13
                        font.weight: item.isCurrent ? Font.Medium : Font.Normal
                        elide: Text.ElideRight
                        Layout.fillWidth: true

                        Behavior on color { ColorAnimation { duration: 150 } }
                    }

                    Rectangle {
                        implicitWidth: 6
                        implicitHeight: 6
                        radius: 3
                        color: ThemeManager.accent
                        opacity: item.isCurrent ? 1.0 : 0.0
                        scale: item.isCurrent ? 1.0 : 0.4

                        Behavior on opacity { NumberAnimation { duration: 150 } }
                        Behavior on scale { NumberAnimation { duration: 150; easing.type: Easing.OutBack } }
                    }
                }
            }
        }
    }
}
