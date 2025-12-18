#include "SharedMemoryServerCommunicator.h"
#include <QDataStream>
#include <QBuffer>
#include <QThread>

const QString SharedMemoryServerCommunicator::SHARED_MEMORY_KEY = "ChatAppSharedMemory";
const QString SharedMemoryServerCommunicator::SEMAPHORE_KEY = "ChatAppSemaphore";
static int globalMessageId = 0;

SharedMemoryServerCommunicator::SharedMemoryServerCommunicator(QObject *parent)
    : ICommunicator(parent), running(false)
{
    // create semaphore
    semaphore = new QSystemSemaphore(SEMAPHORE_KEY, 1, QSystemSemaphore::Create);

    // create shared memory
    sharedMemory = new QSharedMemory(SHARED_MEMORY_KEY, this);

    pollTimer = new QTimer(this);
    connect(pollTimer, &QTimer::timeout, this, &SharedMemoryServerCommunicator::checkForMessages);
}

SharedMemoryServerCommunicator::~SharedMemoryServerCommunicator() {
    stop();
    delete semaphore;
}

bool SharedMemoryServerCommunicator::start() {
    if (sharedMemory->isAttached()) {
        sharedMemory->detach();
    }

    // create shared memory
    if (!sharedMemory->create(BUFFER_SIZE)) {
        if (sharedMemory->error() == QSharedMemory::AlreadyExists) {
            if (!sharedMemory->attach()) {
                emit errorOccurred("Failed to attach to shared memory");
                return false;
            }
        } else {
            emit errorOccurred("Failed to create shared memory: " + sharedMemory->errorString());
            return false;
        }
    }

    // clear shared memory
    semaphore->acquire();
    char *data = static_cast<char*>(sharedMemory->data());
    memset(data, 0, BUFFER_SIZE);
    semaphore->release();

    running = true;
    pollTimer->start(100);

    emit started();
    return true;
}

void SharedMemoryServerCommunicator::stop() {
    running = false;
    pollTimer->stop();

    if (sharedMemory->isAttached()) {
        sharedMemory->detach();
    }
}

void SharedMemoryServerCommunicator::sendMessage(const QString& msg) {
    broadcastMessage(msg);
}

bool SharedMemoryServerCommunicator::isRunning() const {
    return running;
}

QString SharedMemoryServerCommunicator::getConnectionInfo() const {
    return "Shared Memory Key: " + SHARED_MEMORY_KEY;
}

void SharedMemoryServerCommunicator::checkForMessages() {
    if (!running || !sharedMemory->isAttached())
        return;

    semaphore->acquire();

    char *data = static_cast<char*>(sharedMemory->data());

    if (data[0] == 1) {
        QString message = QString::fromUtf8(data + 1);
        data[0] = 0;
        semaphore->release();

        emit messageReceived(message);

        broadcastMessage(message);
        return;
    }

    semaphore->release();
}

void SharedMemoryServerCommunicator::broadcastMessage(const QString& msg) {
    if (!running || !sharedMemory->isAttached())
        return;

    semaphore->acquire();

    char *data = static_cast<char*>(sharedMemory->data());

    ++globalMessageId;
    memcpy(data + 1, &globalMessageId, sizeof(int));

    QByteArray msgBytes = msg.toUtf8();
    int maxLen = BUFFER_SIZE - 1 - sizeof(int);
    int len = qMin(msgBytes.size(), maxLen);

    memcpy(data + 1 + sizeof(int), msgBytes.constData(), len);
    data[1 + sizeof(int) + len] = '\0';

    data[0] = 2;
    semaphore->release();

    QThread::msleep(50);

    semaphore->acquire();
    data[0] = 0;
    semaphore->release();

}

