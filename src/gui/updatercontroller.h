#ifndef UPDATERCONTROLLER_H
#define UPDATERCONTROLLER_H

#include <QObject>
#include <QString>

class QNetworkAccessManager;
class QNetworkReply;

// UI-independent part of the updater dialog (CkbUpdaterDialog), shared by the Widgets and QML UIs:
// the links for a new version, its download, the SHA-256 shown to
// the user, and opening the downloaded update.
class UpdaterController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString version READ version WRITE setVersion NOTIFY versionChanged)
    Q_PROPERTY(QString releaseUrl READ releaseUrl NOTIFY versionChanged)
    Q_PROPERTY(QString downloadUrl READ downloadUrl NOTIFY versionChanged)
    Q_PROPERTY(bool downloading READ downloading NOTIFY downloadingChanged)
public:
    // QML creates it empty and sets the version
    explicit UpdaterController(QObject* parent = nullptr);
    explicit UpdaterController(const QString& version, QObject* parent = nullptr);

    inline QString version() const { return _version; }
    // Also sets the links; not while downloading
    void setVersion(const QString& version);
    // The release page, and the file the update downloads (the .dmg on macOS, the source
    // archive elsewhere)
    QString releaseUrl() const;
    inline QString downloadUrl() const { return _url; }
    // ".dmg" on macOS, ".tar.gz" elsewhere
    static QString fileSuffix();
    // The saved update, in a new private folder under the temp directory; empty before
    // downloadComplete()
    Q_INVOKABLE QString downloadPath() const;

    inline bool downloading() const { return _manager != nullptr; }
    // Starts the download once; progress() follows, then downloadComplete() or downloadFailed()
    Q_INVOKABLE void startDownload();
    // Opens the downloaded update (mounts the image and opens its package on macOS, extracts
    // the source and opens its folder elsewhere), then quits the app
    Q_INVOKABLE void installAndQuit();

signals:
    void versionChanged();
    void downloadingChanged();
    // A total of 0 means the size isn't known (also sent when the download ends)
    void progress(qint64 received, qint64 total);
    // The file is saved; sha256 is its hash in hex
    void downloadComplete(const QString& sha256);
    // Nothing was saved; a new startDownload() may try again
    void downloadFailed(const QString& error);

private:
    void downloadProgress(qint64 received, qint64 total);
    void downloadFinished(QNetworkReply* reply);
    // Drops the reply and the network manager, so a new download can start
    void fail(QNetworkReply* reply, const QString& error);

    QString _version;
    QString _url;
    QString _downloadDir;
    QNetworkAccessManager* _manager = nullptr;
    QNetworkReply* _reply = nullptr;
};

#endif // UPDATERCONTROLLER_H
