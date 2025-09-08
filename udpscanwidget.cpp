#include <QMessageBox>
#include <QFile>

#include "udpscanwidget.h"
#include "ui_udpscanwidget.h"

UdpScanWidget::UdpScanWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UdpScanWidget)
{
    ui->setupUi(this);

    udpSocket = new QUdpSocket(this);

    loadSettings();

    ui->startBtn->setEnabled(true);
    ui->stopBtn->setEnabled(false);
}

UdpScanWidget::~UdpScanWidget()
{
    delete ui;
}


void UdpScanWidget::on_startBtn_clicked()
{
    if (!validateInput())
        return;

    QString ip = ui->ipEdit->text().trimmed();
    quint16 port = ui->portEdit->text().toUShort();

    QByteArray data("scan start");
    udpSocket->writeDatagram(data, QHostAddress(ip), port);

    saveSettings();

    ui->ipEdit->setEnabled(false);
    ui->portEdit->setEnabled(false);
    ui->startBtn->setEnabled(false);
    ui->stopBtn->setEnabled(true);
}


void UdpScanWidget::on_stopBtn_clicked()
{
   if (!validateInput())
        return;

    QString ip = ui->ipEdit->text().trimmed();
    quint16 port = ui->portEdit->text().toUShort();

    QByteArray data("scan stop");
    udpSocket->writeDatagram(data, QHostAddress(ip), port);

    saveSettings();

    ui->ipEdit->setEnabled(true);
    ui->portEdit->setEnabled(true);
    ui->startBtn->setEnabled(true);
    ui->stopBtn->setEnabled(false);
}

bool UdpScanWidget::validateInput()
{
    QHostAddress addr;
    if (!addr.setAddress(ui->ipEdit->text().trimmed())) {
        QMessageBox::warning(this, "输入错误", "请输入合法的IP地址！");
        return false;
    }

    bool ok;
    quint16 port = ui->portEdit->text().toUShort(&ok);
    if (!ok || port < 1 || port > 65535) {
        QMessageBox::warning(this, "输入错误", "请输入合法的端口号 (1-65535)！");
        return false;
    }

    return true;
}

void UdpScanWidget::saveSettings()
{
    QFile file("settings.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << ui->ipEdit->text().trimmed() << "\n";
        out << ui->portEdit->text().trimmed() << "\n";
    }
}

void UdpScanWidget::loadSettings()
{
    QFile file("settings.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString ip = in.readLine().trimmed();
        QString port = in.readLine().trimmed();
        if (!ip.isEmpty()) ui->ipEdit->setText(ip);
        if (!port.isEmpty()) ui->portEdit->setText(port);
    }
}
