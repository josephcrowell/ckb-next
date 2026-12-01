#ifndef CKBUPDATER_H
#define CKBUPDATER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "ckbversionnumber.h"

class CkbUpdater : public QObject
{
    Q_OBJECT
public:
    explicit CkbUpdater(QObject *parent = nullptr);
    void checkForNewVersion();

private:
    QNetworkAccessManager* _accessManager;
    CkbVersionNumber getLatestVersion(const QByteArray& bytes);
    CkbVersionNumber latestVer;
    QString parseChangeLog(const QByteArray& bytes);

signals:
    // An empty version means ckb-next is up to date
    void checkedForNewVer(QString ver, QString changelog);
    // The latest version couldn't be found out (no network, or an unreadable version file)
    void checkFailed(QString error);

private slots:
    void finished(QNetworkReply* reply);
};

#endif // CKBUPDATER_H
