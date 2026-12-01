#ifndef CKBUPDATERWIDGET_H
#define CKBUPDATERWIDGET_H

#include <QDialog>
#include <QWidget>

class UpdaterController;

namespace Ui {
class CkbUpdaterWidget;
}

class CkbUpdaterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CkbUpdaterDialog(const QString& ver,  const QString& changelog, QWidget *parent = nullptr);
    ~CkbUpdaterDialog();

private slots:
    void on_remindMeLaterButton_clicked();
    void on_updateButton_clicked();
    void downloadProgress(qint64 bytesReceived, qint64 bytesTotal);
    void downloadComplete(const QString& sha256);
    void downloadFailed(const QString& error);

private:
    Ui::CkbUpdaterWidget *ui;
    UpdaterController* _controller;
};

#endif // CKBUPDATERWIDGET_H
