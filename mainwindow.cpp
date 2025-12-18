#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "TcpServerCommunicator.h"
#include "SharedMemoryServerCommunicator.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , communicator(nullptr)
{
    ui->setupUi(this);

    connect(ui->startButton, &QPushButton::clicked, this, [=]() {
        if(!communicator || !communicator->isRunning()) {
            // mode selection
           bool useTCP = ui->tcpRadioButton->isChecked();

            if (useTCP) {
                communicator = new TcpServerCommunicator(this);
            } else {
                communicator = new SharedMemoryServerCommunicator(this);
            }

            // Connect signals
            connect(communicator, &ICommunicator::started, this, [=]() {
                ui->logBox->append("-- Server started");
                ui->logBox->append("-- Connection info: " + communicator->getConnectionInfo());
                ui->startButton->setText("Stop Server");
                ui->tcpRadioButton->setEnabled(false);
                ui->sharedMemoryRadioButton->setEnabled(false);
            });

            connect(communicator, &ICommunicator::messageReceived, this, [=](QString msg) {
                ui->logBox->append("(message) " + msg);
                communicator->sendMessage(msg);
            });

            connect(communicator, &ICommunicator::clientConnected, this, [=]() {
                ui->logBox->append("-- Client connected");
            });

            connect(communicator, &ICommunicator::clientDisconnected, this, [=]() {
                ui->logBox->append("-- Client disconnected");
            });

            connect(communicator, &ICommunicator::errorOccurred, this, [=](QString error) {
                ui->logBox->append("-- Error: " + error);
            });

            // Start the server
            if (!communicator->start()) {
                delete communicator;
                communicator = nullptr;
            }
        } else {
            // Stop server
            communicator->stop();
            ui->logBox->append("-- Server stopped");
            ui->startButton->setText("Start Server");
            ui->tcpRadioButton->setEnabled(true);
            ui->sharedMemoryRadioButton->setEnabled(true);
            communicator->deleteLater();
            communicator = nullptr;
        }
    });
}

MainWindow::~MainWindow()
{
    if (communicator) {
        communicator->stop();
    }
    delete ui;
}
