#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QByteArray>
#include <QDate>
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
    void saveSerialConfig();
    void saveTcpConfig();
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
    QByteArray buildSendPayload() const;
    void applyPlcForwardGateFromTcp(const QByteArray &data);
    void updatePlcForwardGateUi();
    /// 开/关定时发送（同步勾选框）；PLC 0x01/0x00 与手动勾选共用。
    void setTimedSendEnabled(bool enabled);
    /// 定时发送固定命令 DR1FF0000\\r（不读发送区）。
    void sendPlcAutoReadCommand();
    /// 拆行处理串口数据：忽略 ST，仅解析/收集 DT；返回待转发 PLC 的 DT 原始字节（含行尾）。
    QByteArray processSerialReceivedChunk(const QByteArray &chunk);
    void clearGaugeDisplays();
    void setupGaugeDialLook();
    void loadConfig();
    void writeLogLine(const QString &line);
    QString bytesToLogPayload(const QByteArray &data) const;

    Ui::MainWindow *ui;
    QSerialPort *m_serial = nullptr;
    QTcpSocket *m_tcp = nullptr;
    QTimer *m_sendTimer = nullptr;
    bool m_serialOpen = false;
    bool m_tcpConnected = false;
    /// 由 PLC 经 TCP 下发的单字节 0x01/0x00（十六进制 1/0）控制：为 true 时才把串口接收转发到 PLC。
    bool m_plcForwardAllowed = false;
    /// 累积串口数据，按 `\r`/`\n` 拆行；仅处理 DT 行（忽略 ST）。
    QByteArray m_serialGaugeBuffer;
    /// 下一行解析结果写入千分表 1 还是 2（两行一对：先 1 后 2）。
    bool m_nextGaugeLineToFirst = true;
    /// 当前日志文件对应日期（跨天时自动切换）。
    QDate m_logDate;
};

#endif // MAINWINDOW_H
