#include "udpscanwidget.h"

#include <QApplication>

static const char* gs_ver_str = "v1.00";

int main(int argc, char *argv[])
{
    if(QT_VERSION>=QT_VERSION_CHECK(5,6,0))
            QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);


    QApplication a(argc, argv);
    UdpScanWidget w;

    QString title_str = QString("%1 %2").arg(a.applicationName(), gs_ver_str);
    w.setWindowTitle(title_str);

    w.show();
    return a.exec();
}
