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
        const QString error = reply->errorString();
        reply->deleteLater();
        _manager->deleteLater();
        _manager = nullptr;
        _reply = nullptr;
        _redirectCount = 0;
        emit downloadFailed(error);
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
        QDir dir;
        dir.mkdir("/tmp/ckb-next/");
        QFile outFile(QString("/tmp/ckb-next/v") + _version + fileSuffix());
        if(outFile.open(QFile::WriteOnly)) {
            outFile.write(download);
            outFile.close();
        }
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

void UpdaterController::installAndQuit(){
    const QString suffix = fileSuffix();
    QProcess process;
#if defined(Q_OS_MAC)
    // Unmount any old ckb-next volume that might exist
    QStringList detachArgs("detach");
    detachArgs << QString("/Volumes/ckb-next/");
    process.execute("hdiutil", detachArgs);

    // Mount the new image
    QStringList attachArgs("attach");
    attachArgs << QString("/tmp/ckb-next/v") + _version + suffix;
    process.execute("hdiutil", attachArgs);

    // Open the mpkg inside
    process.execute("open", QStringList(QString("/Volumes/ckb-next/ckb-next.mpkg")));
#elif defined(Q_OS_LINUX)
    QStringList tarpit("-xzf");
    tarpit << "/tmp/ckb-next/v" + _version + suffix;
    tarpit << "-C";
    tarpit << "/tmp/ckb-next/";
    process.execute("tar", tarpit);
    process.execute("xdg-open", QStringList(QString("/tmp/ckb-next/ckb-next-") + _version ));
#endif
    // Close the GUI
    qApp->quit();
}
