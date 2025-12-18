#ifndef SHAREDMEMORYSERVERCOMMUNICATOR_H
#define SHAREDMEMORYSERVERCOMMUNICATOR_H

#include "ICommunicator.h"
#include <QSharedMemory>
#include <QSystemSemaphore>
#include <QTimer>

class SharedMemoryServerCommunicator : public ICommunicator {
    Q_OBJECT
public:
    explicit SharedMemoryServerCommunicator(QObject *parent = nullptr);
    ~SharedMemoryServerCommunicator() override;

    bool start() override;
    void stop() override;
    void sendMessage(const QString& msg) override;
    bool isRunning() const override;
    QString getConnectionInfo() const override;

private:
    void checkForMessages();
    void broadcastMessage(const QString& msg);

    QSharedMemory *sharedMemory;
    QSystemSemaphore *semaphore;
    QTimer *pollTimer;
    bool running;

    static const QString SHARED_MEMORY_KEY;
    static const QString SEMAPHORE_KEY;
    static const int BUFFER_SIZE = 4096;
};

#endif // SHAREDMEMORYSERVERCOMMUNICATOR_H
