#ifndef UPDATERCONTROLLER_H
#define UPDATERCONTROLLER_H

#include <QObject>
#include <QString>

class QNetworkAccessManager;
class QNetworkReply;

// UI-independent part of the updater dialog (CkbUpdaterDialog), shared by the Widgets and QML UIs:
// the links for a new version, its download through the allowed redirects, the SHA-256 shown to
// the user, and opening the downloaded update.
class UpdaterController : public QObject
{
    Q_OBJECT
public:
    explicit UpdaterController(const QString& version, QObject* parent = nullptr);

    inline QString version() const { return _version; }
    // The release page, and the file the update downloads (the .dmg on macOS, the source
    // archive elsewhere)
    QString releaseUrl() const;
    inline QString downloadUrl() const { return _url; }
    // ".dmg" on macOS, ".tar.gz" elsewhere
    static QString fileSuffix();

    inline bool downloading() const { return _manager != nullptr; }
    // Starts the download once; progress() follows, then downloadComplete() or downloadFailed()
    void startDownload();
    // Opens the downloaded update (mounts the image and opens its package on macOS, extracts
    // the source and opens its folder elsewhere), then quits the app
    void installAndQuit();

signals:
    // A total of 0 means the size isn't known (between redirects)
    void progress(qint64 received, qint64 total);
    // The file is saved; sha256 is its hash in hex
    void downloadComplete(const QString& sha256);
    // Nothing was saved; a new startDownload() may try again
    void downloadFailed(const QString& error);

private:
    void downloadProgress(qint64 received, qint64 total);
    void downloadFinished(QNetworkReply* reply);

    QString _version;
    QString _url;
    QNetworkAccessManager* _manager = nullptr;
    QNetworkReply* _reply = nullptr;
    int _redirectCount = 0;
};

#endif // UPDATERCONTROLLER_H
