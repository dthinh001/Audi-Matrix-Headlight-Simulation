#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QSerialPort>
#include <QList>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onDataReceived();

private:
    void updateLEDs(uint8_t state);
    void updateStatus(uint8_t detect);

    QList<QLabel*> leds;
    QLabel *statusLabel;
    QSerialPort *serial;
};

#endif // MAINWINDOW_H
