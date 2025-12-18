#include "TcpServerCommunicator.h"

TcpServerCommunicator::TcpServerCommunicator(QObject *parent)
    : ICommunicator(parent)
{
    server = new QTcpServer(this);

    connect(server, &QTcpServer::newConnection, this, [=]() {
        QTcpSocket *client = server->nextPendingConnection();
        clients.append(client);

        emit clientConnected();

        QThread *thread = new QThread(this);
        client->moveToThread(thread);
        thread->start();

        connect(client, &QTcpSocket::readyRead, this, [=]() {
            QByteArray message = client->readAll();
            emit messageReceived(QString::fromUtf8(message));
        });

        connect(client, &QTcpSocket::disconnected, this, [=]() {
            emit clientDisconnected();
            clients.removeOne(client);
            client->deleteLater();
            thread->quit();
            thread->deleteLater();
        });
    });
}

TcpServerCommunicator::~TcpServerCommunicator() {
    stop();
}

bool TcpServerCommunicator::start() {
    if (!server->listen(QHostAddress::Any, 8080)) {
        emit errorOccurred("Server failed to start");
        return false;
    }
    emit started();
    return true;
}

void TcpServerCommunicator::stop() {
    for(QTcpSocket *c : clients) {
        c->disconnectFromHost();
    }
    server->close();
    clients.clear();
}

void TcpServerCommunicator::sendMessage(const QString& msg) {
    QByteArray data = msg.toUtf8();
    for (QTcpSocket *c : clients) {
        if (c->state() == QAbstractSocket::ConnectedState) {
            c->write(data);
        }
    }
}

bool TcpServerCommunicator::isRunning() const {
    return server->isListening();
}

QString TcpServerCommunicator::getConnectionInfo() const {
    return getLocalIPAddress();
}

QString TcpServerCommunicator::getLocalIPAddress() const {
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
