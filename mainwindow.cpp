#include "mainwindow.h"
#include "./ui_mainwindow.h"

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
            ui->logBox->append("-- Server started on port 8080");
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
