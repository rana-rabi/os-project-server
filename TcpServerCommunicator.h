#ifndef TCPSERVERCOMMUNICATOR_H
#define TCPSERVERCOMMUNICATOR_H

#include "ICommunicator.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QThread>
#include <QList>
#include <QNetworkInterface>

class TcpServerCommunicator : public ICommunicator {
    Q_OBJECT
public:
    explicit TcpServerCommunicator(QObject *parent = nullptr);
    ~TcpServerCommunicator() override;

    bool start() override;
    void stop() override;
    void sendMessage(const QString& msg) override;
    bool isRunning() const override;
    QString getConnectionInfo() const override;

private:
    QTcpServer *server;
    QList<QTcpSocket*> clients;
    QString getLocalIPAddress() const;
};

#endif // TCPSERVERCOMMUNICATOR_H
