import QtQuick
import QtQuick.Controls.Fusion
import QtQuick.Layouts

// The K95L's Lighting tab, as LegacyLightWidget: its lights are only set on the keyboard, so
// the tab explains how.
Item {
    SystemPalette {
        id: colors
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 6

        Label {
            Layout.fillWidth: true
            Layout.minimumHeight: 23
            verticalAlignment: Text.AlignVCenter
            text: qsTranslate("LegacyLightWidget", "Hardware Lighting")
            font.bold: true
        }
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 1
            color: colors.mid
        }
        Label {
            Layout.fillWidth: true
            text: qsTranslate("LegacyLightWidget", "This device only supports lighting set in hardware. This means that in order to program your lighting settings you must perform the following steps on the keyboard:")
            wrapMode: Text.WordWrap
        }
        Label {
            Layout.fillWidth: true
            text: qsTranslate("LegacyLightWidget", "<html><head/><body><ol style=\"margin-top: 0px; margin-bottom: 0px; margin-left: 0px; margin-right: 0px; -qt-list-indent: 1;\"><li style=\" margin-top:12px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Select the mode to program the lights for by pressing the correct button (M1, M2 or M3).</li><li style=\" margin-top:12px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Hold down the lighting programming button (to the left of the brightness button) until the ring around it starts flashing.</li><li style=\" margin-top:12px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Press each key you want to toggle the light for.</li><li style=\" margin-top:12px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">Once finished, hold down the lighting programming button once more until the ring stops flashing.</li></ol></body></html>")
            textFormat: Text.RichText
            wrapMode: Text.WordWrap
        }
        Item {
            Layout.fillHeight: true
        }
    }
}
