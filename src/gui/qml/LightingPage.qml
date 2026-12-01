pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Fusion
import QtQuick.Layouts
import CkbNext

// The Lighting tab, as KbLightWidget: the current mode's keys and colours and, with "Show
// animated", its animations. The colour, brightness and animation controls follow in 3.3-3.4.
Item {
    id: page

    required property DeviceController device

    SystemPalette {
        id: colors
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 6

        RowLayout {
            Layout.fillWidth: true

            Label {
                text: qsTranslate("KbLightWidget", "Colors")
                font.bold: true
            }
            Item {
                Layout.fillWidth: true
            }
            CheckBox {
                text: qsTranslate("KbLightWidget", "Show animated")
                checked: page.device.light.showAnimated
                onClicked: page.device.light.showAnimated = checked
                ToolTip.visible: hovered
                ToolTip.delay: 700
                ToolTip.text: qsTranslate("KbLightWidget", "<html><head/><body><p>If enabled, the same colors will be displayed here as on the keyboard. If disabled, the base colors will be shown.</p><p>Note: The animation preview will be disabled when the window loses focus to preserve computation resources.</p></body></html>")
            }
        }
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 1
            color: colors.mid
        }
        // The keys, as large as the space allows at their aspect ratio (KeyWidgetLayout)
        Item {
            id: keyArea

            Layout.fillWidth: true
            Layout.fillHeight: true

            KeyItem {
                id: keys

                readonly property real fitWidth: aspectRatio > 0 ? Math.min(keyArea.width, keyArea.height * aspectRatio) : 0

                anchors.horizontalCenter: parent.horizontalCenter
                width: fitWidth
                height: aspectRatio > 0 ? fitWidth / aspectRatio : 0
                light: page.device.light
                monochrome: page.device.monochrome
                // Clicking a Strafe's sidelights or an M95's back light switches them on or off
                onSidelightToggled: page.device.light.toggleSidelight()
                onM95LightToggled: page.device.light.toggleM95Light()

                HoverHandler {
                    id: pointer
                }
                // The key's name at the pointer, as QToolTip shows it for KeyWidget
                ToolTip {
                    x: pointer.point.position.x + 12
                    y: pointer.point.position.y + 18
                    visible: keys.hoveredKeyName !== ""
                    text: keys.hoveredKeyName
                }
            }
        }
    }
}
