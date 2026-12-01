#include "updatercontroller.h"
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProcess>
#include <QTemporaryDir>
#include <QUrl>

UpdaterController::UpdaterController(const QString& version, QObject* parent) :
    QObject(parent), _version(version), _url(QString("https://github.com/ckb-next/ckb-next/")){
#ifdef Q_OS_MAC
    // dmg download
    _url.append("releases/download/v");
    _url.append(_version);
    _url.append("/ckb-next_v");
    _url.append(_version);
#ifdef OS_MAC_LEGACY
    _url.append("-legacy");
#endif
    _url.append(".dmg");
#else
    // Source download
    _url.append("archive/v");
    _url.append(_version);
    _url.append(".tar.gz");
#endif
    qDebug() << _url;
}

QString UpdaterController::releaseUrl() const {
    return QString("https://github.com/ckb-next/ckb-next/releases/tag/v") + _version;
}

QString UpdaterController::fileSuffix(){
#ifdef Q_OS_MAC
    return QString(".dmg");
#else
    return QString(".tar.gz");
#endif
}

void UpdaterController::startDownload(){
    if(_manager != nullptr)
        return;

    _manager = new QNetworkAccessManager(this);
    connect(_manager, &QNetworkAccessManager::finished, this, &UpdaterController::downloadFinished);
    _reply = _manager->get(QNetworkRequest(QUrl(_url)));
    connect(_reply, &QNetworkReply::downloadProgress, this, &UpdaterController::downloadProgress);
}

void UpdaterController::downloadProgress(qint64 received, qint64 total){
    // Redirects are handled elsewhere
    if(_reply->hasRawHeader("Location"))
        return;

    emit progress(received, total);
}

void UpdaterController::downloadFinished(QNetworkReply* reply){
    emit progress(0, 0);
    // No network, an HTTP error or a TLS failure: the body isn't the update
    if(reply->error() != QNetworkReply::NoError){
        fail(reply, reply->errorString());
        return;
    }
    _redirectCount++;
    if(_redirectCount > 3){
        reply->deleteLater();
        return;
    }

    QUrl redirect = reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
    if(redirect.isEmpty()) {
        QByteArray download = reply->readAll(); // We can afford to keep the downloaded file in ram
        QCryptographicHash hash(QCryptographicHash::Sha256);
        hash.addData(download);
        // A new private folder (mode 0700): a shared fixed path could be created or linked
        // by another user first. It's kept, since the update is opened from it.
        QTemporaryDir dir(QDir::tempPath() + QStringLiteral("/ckb-next-XXXXXX"));
        if(!dir.isValid()){
            fail(reply, tr("Could not create a folder for the update: %1").arg(dir.errorString()));
            return;
        }
        dir.setAutoRemove(false);
        QFile outFile(dir.filePath(QString("v") + _version + fileSuffix()));
        if(!outFile.open(QFile::WriteOnly) || outFile.write(download) != download.size() || !outFile.flush()){
            fail(reply, tr("Could not save the update to %1: %2").arg(outFile.fileName(), outFile.errorString()));
            return;
        }
        outFile.close();
        _downloadDir = dir.path();
        reply->deleteLater();
        emit downloadComplete(QString(hash.result().toHex()));
    } else {
        QString host = redirect.host();
        if(host != "github-production-release-asset-2e65be.s3.amazonaws.com" && host != "codeload.github.com") {
            reply->deleteLater();
            return;
        }
        _reply = _manager->get(QNetworkRequest(redirect));
        connect(_reply, &QNetworkReply::downloadProgress, this, &UpdaterController::downloadProgress);
    }
}

QString UpdaterController::downloadPath() const {
    if(_downloadDir.isEmpty())
        return QString();
    return _downloadDir + QString("/v") + _version + fileSuffix();
}

void UpdaterController::fail(QNetworkReply* reply, const QString& error){
    reply->deleteLater();
    _manager->deleteLater();
    _manager = nullptr;
    _reply = nullptr;
    _redirectCount = 0;
    emit downloadFailed(error);
}

void UpdaterController::installAndQuit(){
    QProcess process;
#if defined(Q_OS_MAC)
    // Unmount any old ckb-next volume that might exist
    QStringList detachArgs("detach");
    detachArgs << QString("/Volumes/ckb-next/");
    process.execute("hdiutil", detachArgs);

    // Mount the new image
    QStringList attachArgs("attach");
    attachArgs << downloadPath();
    process.execute("hdiutil", attachArgs);

    // Open the mpkg inside
    process.execute("open", QStringList(QString("/Volumes/ckb-next/ckb-next.mpkg")));
#elif defined(Q_OS_LINUX)
    QStringList tarpit("-xzf");
    tarpit << downloadPath();
    tarpit << "-C";
    tarpit << _downloadDir;
    process.execute("tar", tarpit);
    process.execute("xdg-open", QStringList(_downloadDir + QString("/ckb-next-") + _version ));
#endif
    // Close the GUI
    qApp->quit();
}
