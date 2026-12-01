#include "ckbupdaterwidget.h"
#include "ui_ckbupdaterwidget.h"
#include "updatercontroller.h"
#include <QBitmap>
#include <QMessageBox>

CkbUpdaterDialog::CkbUpdaterDialog(const QString& ver, const QString& changelog, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CkbUpdaterWidget), _controller(new UpdaterController(ver, this)){
    ui->setupUi(this);
    QPixmap pixmap = QPixmap(":/img/ckb-next.png").copy(QRect(0, 125, 512, 262)).scaledToWidth(70, Qt::SmoothTransformation);
    ui->iconLabel->setPixmap(pixmap);
    ui->iconLabel->setMask(pixmap.mask());
    ui->versionLabel->setText(QString("ckb-next v") + ver);
    ui->changelogLabel->setText("<a href=\"" + _controller->releaseUrl() + "\" style=\"text-decoration: none;\">v" + ver + " full changelog</a><br /><a href=\"" + _controller->downloadUrl() + "\" style=\"text-decoration: none;\">v" + ver + " manual download</a>");
    ui->changelogTextEdit->setPlainText(changelog);
    ui->progressBar->setValue(0);
    ui->progressBar->hide();
    connect(_controller, &UpdaterController::progress, this, &CkbUpdaterDialog::downloadProgress);
    connect(_controller, &UpdaterController::downloadComplete, this, &CkbUpdaterDialog::downloadComplete);
    connect(_controller, &UpdaterController::downloadFailed, this, &CkbUpdaterDialog::downloadFailed);
}

CkbUpdaterDialog::~CkbUpdaterDialog(){
    delete ui;
}

void CkbUpdaterDialog::on_remindMeLaterButton_clicked(){
    this->close();
}

void CkbUpdaterDialog::on_updateButton_clicked(){
    ui->remindMeLaterButton->setEnabled(false);
    ui->updateButton->setEnabled(false);
    ui->updateButton->setText(tr("Downloading"));
    if(_controller->downloading())
        return;

    ui->progressBar->show();
    _controller->startDownload();
}

void CkbUpdaterDialog::downloadProgress(qint64 bytesReceived, qint64 bytesTotal){
    ui->progressBar->setRange(0, bytesTotal);
    ui->progressBar->setValue(bytesReceived);
}

void CkbUpdaterDialog::downloadComplete(const QString& sha256){
    const QString version = _controller->version();
    QMessageBox::information(this, tr("Download Complete"),     tr("Update has been downloaded to /tmp/ckb-next/v")
                                                                + version + UpdaterController::fileSuffix()
#ifndef Q_OS_MAC
                                                                + tr("<br />You will need to manually compile the source code.")
#endif
                                                                + tr("<br /><br />Optionally, for added security, please check that the following value exists at the bottom of <a href=\"https://github.com/ckb-next/ckb-next/releases/tag/v")
                                                                + version
                                                                + tr("\">this page</a>.<br /><pre>%1</pre><br />Press OK to continue.").arg(sha256));
    _controller->installAndQuit();
}

void CkbUpdaterDialog::downloadFailed(const QString& error){
    QMessageBox::warning(this, tr("Download Failed"), tr("The update could not be downloaded.\n\n%1").arg(error));
    // Back to the start, so the user can try again or close
    ui->progressBar->hide();
    ui->progressBar->setRange(0, 100);
    ui->progressBar->setValue(0);
    ui->updateButton->setText(tr("Update Now"));
    ui->updateButton->setEnabled(true);
    ui->remindMeLaterButton->setEnabled(true);
}
