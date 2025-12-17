#include "mainwindow.h"
#include "./ui_mainwindow.h"

QString getLocalIPAddress();

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    server = new QTcpServer(this);

    connect(ui->startButton, &QPushButton::clicked, this, [=]() {
        if(!server->isListening()){
            if (!server->listen(QHostAddress::Any, 8080)) {
                ui->logBox->append("-- Server failed to start");
                return;
            }

            QString ip = getLocalIPAddress();

            ui->logBox->append("-- Server started on port 8080");
            ui->logBox->append("-- Share this IP with clients: " + ip);

            ui->startButton->setText("Stop Server");}else{
            for(QTcpSocket *c: clients){
                c->disconnectFromHost();
            }
            server->close();
            ui->logBox->append("-- Server stopped");
            ui->startButton->setText("Start Server");
        }
    });

    connect(server, &QTcpServer::newConnection, this, [=]() {
        QTcpSocket *client = server->nextPendingConnection();
        clients.append(client);

        ui->logBox->append("-- Client connected");

        QThread *thread = new QThread(this);
        client->moveToThread(thread);
        thread->start();

        connect(client, &QTcpSocket::readyRead, this, [=]() {
            QByteArray message = client->readAll();
            ui->logBox->append("(message) " + message);

            for (QTcpSocket *c : clients) {
                if (c->state() == QAbstractSocket::ConnectedState) {
                    c->write(message);
                }
            }
        });

        connect(client, &QTcpSocket::disconnected, this, [=]() {
            ui->logBox->append("-- Client disconnected");
            clients.removeOne(client);
            client->deleteLater();
            thread->quit();
            thread->deleteLater();
        });
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString getLocalIPAddress()
{
    const QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();

    for (const QNetworkInterface &iface : interfaces) {

        if (!(iface.flags() & QNetworkInterface::IsUp) ||
            !(iface.flags() & QNetworkInterface::IsRunning) ||
            (iface.flags() & QNetworkInterface::IsLoopBack) ||
            iface.humanReadableName().contains("VMware", Qt::CaseInsensitive) ||
            iface.humanReadableName().contains("Virtual", Qt::CaseInsensitive))
        {
            continue;
        }

        for (const QNetworkAddressEntry &entry : iface.addressEntries()) {
            QHostAddress ip = entry.ip();
            if (ip.protocol() == QAbstractSocket::IPv4Protocol &&
                ip != QHostAddress(QHostAddress::LocalHost))
            {
                return ip.toString();
            }
        }
    }

    return "127.0.0.1";
}
