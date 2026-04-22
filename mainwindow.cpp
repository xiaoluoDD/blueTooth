#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QHostAddress>
#include <QMessageBox>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTcpSocket>
#include <QTimer>

namespace {
QString serialErrorString(QSerialPort::SerialPortError e)
{
    switch (e) {
    case QSerialPort::NoError:
        return QStringLiteral("无错误");
    case QSerialPort::DeviceNotFoundError:
        return QStringLiteral("设备未找到");
    case QSerialPort::PermissionError:
        return QStringLiteral("无权限（可能被其他程序占用）");
    case QSerialPort::OpenError:
        return QStringLiteral("打开失败");
    case QSerialPort::NotOpenError:
        return QStringLiteral("未打开");
    case QSerialPort::WriteError:
        return QStringLiteral("写入错误");
    case QSerialPort::ReadError:
        return QStringLiteral("读取错误");
    case QSerialPort::ResourceError:
        return QStringLiteral("设备被拔出或不可用");
    case QSerialPort::UnsupportedOperationError:
        return QStringLiteral("不支持的操作");
    case QSerialPort::TimeoutError:
        return QStringLiteral("超时");
    case QSerialPort::UnknownError:
    default:
        return QStringLiteral("未知错误");
    }
}

void updateIntervalHint(QLabel *label, int intervalMs)
{
    if (intervalMs <= 0) {
        label->setText(QStringLiteral("（—）"));
        return;
    }
    const double hz = 1000.0 / static_cast<double>(intervalMs);
    label->setText(QStringLiteral("（约 %1 Hz）").arg(hz, 0, 'f', 2));
}
} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_serial = new QSerialPort(this);
    m_tcp = new QTcpSocket(this);
    m_sendTimer = new QTimer(this);
    m_sendTimer->setTimerType(Qt::CoarseTimer);

    ui->comboBaud->setCurrentText(QStringLiteral("115200"));
    updateIntervalHint(ui->labelHzHint, ui->spinIntervalMs->value());

    connect(ui->btnRefreshPorts, &QPushButton::clicked, this, &MainWindow::refreshSerialPorts);
    connect(ui->btnSerialToggle, &QPushButton::clicked, this, &MainWindow::toggleSerialPort);
    connect(ui->btnSendOnce, &QPushButton::clicked, this, &MainWindow::sendManual);
    connect(ui->checkAutoSend, &QCheckBox::toggled, this, &MainWindow::onAutoSendToggled);
    connect(ui->spinIntervalMs, &QSpinBox::valueChanged, this, &MainWindow::onSendIntervalMsChanged);
    connect(m_sendTimer, &QTimer::timeout, this, &MainWindow::onAutoSendTick);

    connect(m_serial, &QSerialPort::readyRead, this, &MainWindow::onSerialReadyRead);
    connect(m_serial, &QSerialPort::errorOccurred, this, &MainWindow::onSerialError);

    connect(ui->btnTcpToggle, &QPushButton::clicked, this, &MainWindow::toggleTcp);
    connect(m_tcp, &QTcpSocket::connected, this, &MainWindow::onTcpConnected);
    connect(m_tcp, &QTcpSocket::disconnected, this, &MainWindow::onTcpDisconnected);
    connect(m_tcp, &QTcpSocket::readyRead, this, &MainWindow::onTcpReadyRead);
    connect(m_tcp, &QTcpSocket::errorOccurred, this, &MainWindow::onTcpError);

    connect(ui->btnClearReceive, &QPushButton::clicked, ui->editReceive, &QPlainTextEdit::clear);

    refreshSerialPorts();
    updatePlcForwardGateUi();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::refreshSerialPorts()
{
    const QString current = ui->comboPort->currentData().toString();
    ui->comboPort->clear();
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : ports) {
        const QString label = info.portName() + QStringLiteral(" — ") + info.description();
        ui->comboPort->addItem(label, info.portName());
    }
    if (!current.isEmpty()) {
        const int idx = ui->comboPort->findData(current);
        if (idx >= 0)
            ui->comboPort->setCurrentIndex(idx);
    }
}

void MainWindow::toggleSerialPort()
{
    if (!m_serialOpen) {
        if (ui->comboPort->count() == 0) {
            QMessageBox::warning(this, QStringLiteral("串口"),
                                 QStringLiteral("未发现可用串口，请检查设备后点击「刷新」。"));
            return;
        }
        const QString portName = ui->comboPort->currentData().toString();
        m_serial->setPortName(portName);
        m_serial->setBaudRate(ui->comboBaud->currentText().toInt());
        m_serial->setDataBits(QSerialPort::Data8);
        m_serial->setParity(QSerialPort::NoParity);
        m_serial->setStopBits(QSerialPort::OneStop);
        m_serial->setFlowControl(QSerialPort::NoFlowControl);

        if (!m_serial->open(QIODevice::ReadWrite)) {
            QMessageBox::critical(this, QStringLiteral("串口"),
                                  QStringLiteral("打开失败：%1").arg(m_serial->errorString()));
            return;
        }
        m_serialOpen = true;
        ui->btnSerialToggle->setText(QStringLiteral("关闭串口"));
        ui->labelSerialState->setText(QStringLiteral("串口：已打开（%1）").arg(portName));
        ui->comboPort->setEnabled(false);
        ui->comboBaud->setEnabled(false);
        ui->btnRefreshPorts->setEnabled(false);
    } else {
        m_sendTimer->stop();
        ui->checkAutoSend->setChecked(false);
        m_serial->close();
        m_serialOpen = false;
        ui->btnSerialToggle->setText(QStringLiteral("打开串口"));
        ui->labelSerialState->setText(QStringLiteral("串口：未打开"));
        ui->comboPort->setEnabled(true);
        ui->comboBaud->setEnabled(true);
        ui->btnRefreshPorts->setEnabled(true);
    }
}

QByteArray MainWindow::buildSendPayload() const
{
    return ui->editSend->toPlainText().toUtf8();
}

void MainWindow::sendManual()
{
    if (!m_serialOpen) {
        QMessageBox::information(this, QStringLiteral("发送"), QStringLiteral("请先打开串口。"));
        return;
    }
    const QByteArray payload = buildSendPayload();
    if (payload.isEmpty())
        return;
    const qint64 n = m_serial->write(payload);
    if (n != payload.size()) {
        QMessageBox::warning(this, QStringLiteral("发送"),
                             QStringLiteral("写入不完整或失败：%1").arg(m_serial->errorString()));
    }
}

void MainWindow::onAutoSendToggled(bool on)
{
    if (on) {
        if (!m_serialOpen) {
            ui->checkAutoSend->setChecked(false);
            QMessageBox::information(this, QStringLiteral("定时发送"), QStringLiteral("请先打开串口。"));
            return;
        }
        m_sendTimer->start(ui->spinIntervalMs->value());
    } else {
        m_sendTimer->stop();
    }
}

void MainWindow::onSendIntervalMsChanged(int ms)
{
    updateIntervalHint(ui->labelHzHint, ms);
    if (m_sendTimer->isActive())
        m_sendTimer->start(ms);
}

void MainWindow::onAutoSendTick()
{
    if (!m_serialOpen)
        return;
    const QByteArray payload = buildSendPayload();
    if (!payload.isEmpty())
        m_serial->write(payload);
}

void MainWindow::updatePlcForwardGateUi()
{
    if (!m_tcpConnected) {
        ui->labelPlcForwardGate->setText(
            QStringLiteral("转发门控：未连接（连接后仅根据 PLC 下发的 0x01/0x00 自动开停串口→PLC 转发）"));
        return;
    }
    if (m_plcForwardAllowed) {
        ui->labelPlcForwardGate->setText(
            QStringLiteral("转发门控：已允许（PLC 已发 0x01）— 串口接收会转发到 PLC"));
    } else {
        ui->labelPlcForwardGate->setText(
            QStringLiteral("转发门控：已停止（等待 PLC 发单字节 0x01；发 0x00 会保持停止）"));
    }
}

void MainWindow::applyPlcForwardGateFromTcp(const QByteArray &data)
{
    bool changed = false;
    for (char ch : data) {
        const auto b = static_cast<unsigned char>(ch);
        if (b == 0x01) {
            if (!m_plcForwardAllowed)
                changed = true;
            m_plcForwardAllowed = true;
        } else if (b == 0x00) {
            if (m_plcForwardAllowed)
                changed = true;
            m_plcForwardAllowed = false;
        }
    }
    if (changed)
        updatePlcForwardGateUi();
}

void MainWindow::appendReceive(const QByteArray &data)
{
    if (data.isEmpty())
        return;
    QString line = QString::fromUtf8(data);
    if (line.contains(QChar::ReplacementCharacter)) {
        line = QStringLiteral("[HEX] ") + QString::fromLatin1(data.toHex(' '));
    }
    ui->editReceive->moveCursor(QTextCursor::End);
    ui->editReceive->insertPlainText(line);
    ui->editReceive->moveCursor(QTextCursor::End);
}

void MainWindow::onSerialReadyRead()
{
    const QByteArray chunk = m_serial->readAll();
    appendReceive(chunk);

    if (m_tcp->state() == QAbstractSocket::ConnectedState && m_plcForwardAllowed)
        m_tcp->write(chunk);
}

void MainWindow::onSerialError(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::NoError)
        return;
    ui->labelSerialState->setText(QStringLiteral("串口：错误 — %1").arg(serialErrorString(error)));
}

void MainWindow::toggleTcp()
{
    if (!m_tcpConnected) {
        const QString ip = ui->editPlcIp->text().trimmed();
        if (ip.isEmpty()) {
            QMessageBox::warning(this, QStringLiteral("PLC"), QStringLiteral("请填写 PLC 的 IP。"));
            return;
        }
        QHostAddress addr;
        if (!addr.setAddress(ip)) {
            QMessageBox::warning(this, QStringLiteral("PLC"), QStringLiteral("IP 地址格式不正确。"));
            return;
        }
        const quint16 port = static_cast<quint16>(ui->spinPlcPort->value());
        ui->btnTcpToggle->setEnabled(false);
        ui->labelTcpState->setText(QStringLiteral("TCP：正在连接 %1:%2 …").arg(ip).arg(port));
        m_tcp->connectToHost(addr, port);
    } else {
        m_tcp->disconnectFromHost();
    }
}

void MainWindow::onTcpConnected()
{
    m_tcpConnected = true;
    m_plcForwardAllowed = false;
    ui->btnTcpToggle->setEnabled(true);
    ui->btnTcpToggle->setText(QStringLiteral("断开 PLC"));
    ui->editPlcIp->setEnabled(false);
    ui->spinPlcPort->setEnabled(false);
    const auto p = m_tcp->peerAddress();
    ui->labelTcpState->setText(QStringLiteral("TCP：已连接 %1:%2")
                                   .arg(p.toString())
                                   .arg(m_tcp->peerPort()));
    updatePlcForwardGateUi();
}

void MainWindow::onTcpDisconnected()
{
    m_tcpConnected = false;
    m_plcForwardAllowed = false;
    ui->btnTcpToggle->setEnabled(true);
    ui->btnTcpToggle->setText(QStringLiteral("连接 PLC"));
    ui->editPlcIp->setEnabled(true);
    ui->spinPlcPort->setEnabled(true);
    ui->labelTcpState->setText(QStringLiteral("TCP：未连接"));
    updatePlcForwardGateUi();
}

void MainWindow::onTcpReadyRead()
{
    const QByteArray data = m_tcp->readAll();
    applyPlcForwardGateFromTcp(data);
    ui->editReceive->moveCursor(QTextCursor::End);
    ui->editReceive->insertPlainText(QStringLiteral("\n[PLC→] "));
    QString line = QString::fromUtf8(data);
    if (line.contains(QChar::ReplacementCharacter))
        line = QString::fromLatin1(data.toHex(' '));
    ui->editReceive->insertPlainText(line);
    ui->editReceive->moveCursor(QTextCursor::End);
}

void MainWindow::onTcpError(QAbstractSocket::SocketError)
{
    ui->btnTcpToggle->setEnabled(true);
    if (!m_tcpConnected)
        ui->labelTcpState->setText(QStringLiteral("TCP：连接失败 — %1").arg(m_tcp->errorString()));
}
