#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFrame>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Layout
    auto central = new QWidget;
    auto vbox = new QVBoxLayout;

    // LED group
    auto ledGroup = new QGroupBox("LED Status");
    auto ledLayout = new QHBoxLayout;
    for (int i = 0; i < 8; ++i) {
        auto ledBox = new QVBoxLayout;
        QLabel *led = new QLabel;
        led->setFixedSize(30, 30);
        led->setFrameShape(QFrame::Box);
        led->setAlignment(Qt::AlignCenter);
        led->setStyleSheet("background-color: gray;");
        leds.append(led);

        QLabel *label = new QLabel(QString("LED%1").arg(i+1));
        label->setAlignment(Qt::AlignCenter);
        ledBox->addWidget(led);
        ledBox->addWidget(label);

        ledLayout->addLayout(ledBox);
    }
    ledGroup->setLayout(ledLayout);
    vbox->addWidget(ledGroup);

    // Detect status
    statusLabel = new QLabel("Detect: UNKNOWN");
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("font-weight: bold;");
    vbox->addWidget(statusLabel);

    central->setLayout(vbox);
    setCentralWidget(central);
    setWindowTitle("LED Matrix Monitor");
    resize(500, 200);

    // Serial
    serial = new QSerialPort(this);
    serial->setBaudRate(QSerialPort::Baud115200);
    serial->setPortName("COM6"); // <<== Thay nếu không dùng COM3

    if (serial->open(QIODevice::ReadOnly)) {
        connect(serial, &QSerialPort::readyRead, this, &MainWindow::onDataReceived);
    } else {
        statusLabel->setText("Serial open failed");
    }
}

MainWindow::~MainWindow() {}

void MainWindow::onDataReceived()
{
    while (serial->bytesAvailable() >= 2) {
        QByteArray buf = serial->read(2);
        uint8_t ledState = static_cast<uint8_t>(buf.at(0));
        uint8_t detect = static_cast<uint8_t>(buf.at(1));
        updateLEDs(ledState);
        updateStatus(detect);
    }
}

void MainWindow::updateLEDs(uint8_t state)
{
    for (int i = 0; i < 8; ++i) {
        bool on = (state >> i) & 0x1;
        leds[7 - i]->setStyleSheet(on ? "background-color: green;" : "background-color: red;");
    }
}

void MainWindow::updateStatus(uint8_t detect)
{
    if (detect == 1)
        statusLabel->setText("Detect: YES");
    else
        statusLabel->setText("Detect: NO");
}
