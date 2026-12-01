pragma ComponentBehavior: Bound

import QtQuick
import CkbNext

// The mode event manager in its own window, as the Widgets KbModeEventMgr dialog: it edits the
// device's current mode's window rules. OK keeps the edits and sets whether the rules are on;
// Cancel restores them; Escape outside an editor and closing the window keep them.
Window {
    id: window

    required property DeviceController device

    title: qsTranslate("KbModeEventMgr", "Mode Event Manager")
    width: 735
    height: 359
    modality: Qt.WindowModal
    color: palette.window

    EventManagerController {
        id: controller
    }

    onClosing: {
        // Rules left empty are disabled; the view lets go of the model before it is deleted
        controller.closed();
        manager.model = null;
    }

    ModeEventManager {
        id: manager

        // No focus here: the manager gives it to OK as QDialog does, and keys it doesn't use
        // reach the manager's own handlers from there
        anchors.fill: parent
        // A real window, so its activation is known here (the Widgets dialog passes it in)
        windowActive: window.active
        modeText: qsTranslate("KbModeEventMgr", "Switch to mode \"%1\" when:").arg(window.device.currentModeName())
        Component.onCompleted: {
            model = controller.model(window.device.currentModeRules());
            ruleEnabled = controller.ruleEnabled();
        }
        onAccepted: (enabled) => {
            controller.accept(enabled);
            window.close();
        }
        onRejected: {
            controller.reject();
            window.close();
        }
        onEscapePressed: window.close()
    }
}
