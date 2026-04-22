#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSerialPort>
#include <QTcpSocket>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QTimer;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void refreshSerialPorts();
    void toggleSerialPort();
    void sendManual();
    void onAutoSendToggled(bool on);
    void onSendIntervalMsChanged(int ms);
    void onSerialReadyRead();
    void onSerialError(QSerialPort::SerialPortError error);

    void toggleTcp();
    void onTcpConnected();
    void onTcpDisconnected();
    void onTcpReadyRead();
    void onTcpError(QAbstractSocket::SocketError error);

    void onAutoSendTick();

private:
    void appendReceive(const QByteArray &data);
    QByteArray buildSendPayload() const;
    void applyPlcForwardGateFromTcp(const QByteArray &data);
    void updatePlcForwardGateUi();

    Ui::MainWindow *ui;
    QSerialPort *m_serial = nullptr;
    QTcpSocket *m_tcp = nullptr;
    QTimer *m_sendTimer = nullptr;
    bool m_serialOpen = false;
    bool m_tcpConnected = false;
    /// 由 PLC 经 TCP 下发的单字节 0x01/0x00（十六进制 1/0）控制：为 true 时才把串口接收转发到 PLC。
    bool m_plcForwardAllowed = false;
};

#endif // MAINWINDOW_H
