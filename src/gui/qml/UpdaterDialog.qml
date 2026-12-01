pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls.Fusion
import QtQuick.Dialogs
import QtQuick.Layouts
import CkbNext

// A newer ckb-next version, as the Widgets updater dialog: the changelog and links, Update Now
// (download, then open the update and quit) and Remind Me Later.
Window {
    id: window

    required property string version
    required property string changelog

    // Back to the start after a failed download, so the user can try again or close
    function reset() {
        bar.visible = false;
        bar.indeterminate = false;
        bar.value = 0;
        updateButton.text = qsTranslate("CkbUpdaterWidget", "Update Now");
    }

    title: qsTranslate("CkbUpdaterWidget", "Software Updater")
    width: 654
    height: 410
    minimumWidth: 520
    minimumHeight: 300
    modality: Qt.ApplicationModal
    color: palette.window

    UpdaterController {
        id: updater

        version: window.version
        onProgress: (received, total) => {
            bar.indeterminate = total <= 0;
            bar.to = Math.max(total, 1);
            bar.value = received;
        }
        onDownloadComplete: (sha256) => {
            let text = qsTranslate("CkbUpdaterDialog", "Update has been downloaded to %1").arg(updater.downloadPath());
            if (Qt.platform.os !== "osx")
                text += qsTranslate("CkbUpdaterDialog", "<br />You will need to manually compile the source code.");
            text += qsTranslate("CkbUpdaterDialog", "<br /><br />Optionally, for added security, please check that the following value exists at the bottom of <a href=\"https://github.com/ckb-next/ckb-next/releases/tag/v")
                + updater.version
                + qsTranslate("CkbUpdaterDialog", "\">this page</a>.<br /><pre>%1</pre><br />Press OK to continue.").arg(sha256);
            message.show(qsTranslate("CkbUpdaterDialog", "Download Complete"), text, () => updater.installAndQuit());
        }
        onDownloadFailed: (error) => {
            message.show(qsTranslate("CkbUpdaterDialog", "Download Failed"),
                qsTranslate("CkbUpdaterDialog", "The update could not be downloaded.\n\n%1").arg(error),
                () => window.reset());
        }
    }

    Shortcut {
        sequences: [StandardKey.Cancel]
        enabled: !updater.downloading
        onActivated: window.close()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 9
        spacing: 6

        // The keyboard part of the app icon, as the Widgets dialog crops it
        Image {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: 70
            Layout.preferredHeight: 70 * 262 / 512
            source: "qrc:/img/ckb-next.png"
            sourceClipRect: Qt.rect(0, 125, 512, 262)
            fillMode: Image.PreserveAspectFit
            smooth: true
        }
        Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            text: "ckb-next v" + window.version
            font.bold: true
        }
        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 1
            color: window.palette.mid
        }
        Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            text: qsTranslate("CkbUpdaterWidget", "A new version of ckb-next has been released.")
        }
        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumWidth: 500

            TextArea {
                readOnly: true
                wrapMode: TextEdit.Wrap
                text: window.changelog
            }
        }
        Label {
            Layout.fillWidth: true
            text: "<a href=\"" + updater.releaseUrl + "\" style=\"text-decoration: none;\">v" + window.version
                + " full changelog</a><br /><a href=\"" + updater.downloadUrl
                + "\" style=\"text-decoration: none;\">v" + window.version + " manual download</a>"
            textFormat: Text.StyledText
            onLinkActivated: (link) => Qt.openUrlExternally(link)
            HoverHandler {
                cursorShape: parent.hoveredLink ? Qt.PointingHandCursor : Qt.ArrowCursor
            }
        }
        ProgressBar {
            id: bar

            Layout.fillWidth: true
            visible: false
        }
        RowLayout {
            Layout.fillWidth: true

            Item {
                Layout.fillWidth: true
            }
            Button {
                id: updateButton

                enabled: !updater.downloading
                text: qsTranslate("CkbUpdaterWidget", "Update Now")
                onClicked: {
                    text = qsTranslate("CkbUpdaterDialog", "Downloading");
                    bar.visible = true;
                    updater.startDownload();
                }
            }
            Button {
                enabled: !updater.downloading
                text: qsTranslate("CkbUpdaterWidget", "Remind Me Later")
                onClicked: window.close()
            }
        }
    }

    // A new dialog for each message (Qt 6.11's non-native MessageDialog repeats its buttons
    // when reopened); done() runs after it closes, however it was closed
    Loader {
        id: message

        property string title
        property string text
        property var done: null

        function show(title, text, done) {
            message.title = title;
            message.text = text;
            message.done = done;
            active = true;
        }
        function finish() {
            const done = message.done;
            message.done = null;
            active = false;
            if (done)
                done();
        }

        active: false
        sourceComponent: MessageDialog {
            title: message.title
            text: message.text
            buttons: MessageDialog.Ok
            Component.onCompleted: open()
            onVisibleChanged: {
                if (!visible)
                    Qt.callLater(message.finish);
            }
        }
    }
}
