#ifndef UDPSCANWIDGET_H
#define UDPSCANWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QUdpSocket>

QT_BEGIN_NAMESPACE
namespace Ui { class UdpScanWidget; }
QT_END_NAMESPACE

class UdpScanWidget : public QWidget
{
    Q_OBJECT

public:
    UdpScanWidget(QWidget *parent = nullptr);
    ~UdpScanWidget();

private slots:
    void on_startBtn_clicked();

    void on_stopBtn_clicked();

private:
    Ui::UdpScanWidget *ui;

private:
    bool validateInput();
    void saveSettings();
    void loadSettings();

private:
    QUdpSocket *udpSocket;
};
#endif // UDPSCANWIDGET_H
