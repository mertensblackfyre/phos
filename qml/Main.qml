pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls
import Phos

ApplicationWindow {
    width: 960
    height: 640
    visible: true
    title: "phos"
    color: ThemeManager.background

    Behavior on color { ColorAnimation { duration: 200 } }

    Vault {
        id: appVault
    }

    ThemePicker {
        id: themePicker
    }

    SettingsPopup {
        id: settingsPopup
        vault: appVault
        onOpenThemePicker: themePicker.open()
    }

    SplitView {
        anchors.fill: parent

        handle: Rectangle {
            id: splitHandle
            implicitWidth: 1
            color: SplitHandle.hovered || SplitHandle.pressed
                 ? ThemeManager.accent : ThemeManager.border

            Behavior on color { ColorAnimation { duration: 150 } }

            containmentMask: Item {
                x: -4
                width: 9
                height: splitHandle.height
            }
        }

        FileTree {
            SplitView.preferredWidth: 240
            SplitView.minimumWidth: 170
            vault: appVault
            closeTabs: path => tabs.closeUnder(path)
            onFileSelected: path => tabs.openFile(path)
            onThemePickerRequested: themePicker.open()
            onSettingsRequested: settingsPopup.open()
        }

        EditorTabs {
            id: tabs
            vault: appVault
            SplitView.fillWidth: true
            onNewNoteRequested: {
                const path = appVault.createNote()
                if (path)
                    openFile(path)
            }
        }
    }

    Shortcut {
        sequences: [StandardKey.Save]
        onActivated: tabs.saveCurrent()
    }
    Shortcut {
        sequences: [StandardKey.New]
        onActivated: {
            const path = appVault.createNote()
            if (path)
                tabs.openFile(path)
        }
    }
    Shortcut {
        sequences: [StandardKey.Close]
        onActivated: tabs.closeCurrent()
    }
    Shortcut {
        sequence: "Ctrl+Shift+T"
        onActivated: ThemeManager.nextTheme()
    }
    Shortcut {
        sequence: "Ctrl+,"
        onActivated: settingsPopup.open()
    }
    onClosing: close => close.accepted = tabs.saveAll()

    palette {
        window: ThemeManager.surface
        windowText: ThemeManager.text
        base: ThemeManager.background
        text: ThemeManager.text
        button: ThemeManager.border
        buttonText: ThemeManager.text
        light: ThemeManager.border
        midlight: ThemeManager.border
        highlight: ThemeManager.accent
    }
}
