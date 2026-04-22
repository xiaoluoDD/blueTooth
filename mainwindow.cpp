#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QCoreApplication>
#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QFont>
#include <QFile>
#include <QHostAddress>
#include <QLabel>
#include <QMessageBox>
#include <QSettings>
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

/// 千分表字段按字节转 ASCII（Latin-1）；只去掉首尾 0x00，避免误删数字里的合法字符。
QString gaugeFieldToAsciiText(const QByteArray &field)
{
    QString s = QString::fromLatin1(field);
    while (!s.isEmpty() && s.back().unicode() == 0)
        s.chop(1);
    while (!s.isEmpty() && s.front().unicode() == 0)
        s.remove(0, 1);
    return s;
}

/// 省略小数点前的多余前导 0（保留负号；整数全 0 时显示为 0）。
QString stripLeadingZerosBeforeDecimal(const QString &input)
{
    int i = 0;
    QString sign;
    if (i < input.size() && (input.at(i) == QLatin1Char('-') || input.at(i) == QLatin1Char('+'))) {
        sign = input.at(i);
        ++i;
    }
    const int dot = input.indexOf(QLatin1Char('.'), i);
    if (dot < 0)
        return input;

    QString intPart = input.mid(i, dot - i);
    const QString tail = input.mid(dot);

    while (intPart.size() > 1 && intPart.at(0) == QLatin1Char('0'))
        intPart.remove(0, 1);
    if (intPart.isEmpty())
        intPart = QStringLiteral("0");

    return sign + intPart + tail;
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
    connect(ui->btnSaveSerialConfig, &QPushButton::clicked, this, &MainWindow::saveSerialConfig);
    connect(ui->btnSerialToggle, &QPushButton::clicked, this, &MainWindow::toggleSerialPort);
    connect(ui->btnSendOnce, &QPushButton::clicked, this, &MainWindow::sendManual);
    connect(ui->checkAutoSend, &QCheckBox::toggled, this, &MainWindow::onAutoSendToggled);
    connect(ui->spinIntervalMs, &QSpinBox::valueChanged, this, &MainWindow::onSendIntervalMsChanged);
    connect(m_sendTimer, &QTimer::timeout, this, &MainWindow::onAutoSendTick);

    connect(m_serial, &QSerialPort::readyRead, this, &MainWindow::onSerialReadyRead);
    connect(m_serial, &QSerialPort::errorOccurred, this, &MainWindow::onSerialError);

    connect(ui->btnTcpToggle, &QPushButton::clicked, this, &MainWindow::toggleTcp);
    connect(ui->btnSaveTcpConfig, &QPushButton::clicked, this, &MainWindow::saveTcpConfig);
    connect(m_tcp, &QTcpSocket::connected, this, &MainWindow::onTcpConnected);
    connect(m_tcp, &QTcpSocket::disconnected, this, &MainWindow::onTcpDisconnected);
    connect(m_tcp, &QTcpSocket::readyRead, this, &MainWindow::onTcpReadyRead);
    connect(m_tcp, &QTcpSocket::errorOccurred, this, &MainWindow::onTcpError);

    refreshSerialPorts();
    loadConfig();
    updatePlcForwardGateUi();
    setupGaugeDialLook();
}

void MainWindow::setupGaugeDialLook()
{
    const QString dialStyle = QStringLiteral(
        "QLabel {"
        "  background-color: #f4f7fb;"
        "  border: 5px solid #1e4976;"
        "  border-radius: 100px;"
        "  color: #0c1929;"
        "  padding: 14px;"
        "}");
    for (QLabel *dial : {ui->labelGaugeDial1, ui->labelGaugeDial2}) {
        dial->setAlignment(Qt::AlignCenter);
        dial->setWordWrap(true);
        QFont f = dial->font();
        f.setPointSize(15);
        f.setBold(true);
        dial->setFont(f);
        dial->setStyleSheet(dialStyle);
    }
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

void MainWindow::loadConfig()
{
    const QString cfgPath = QCoreApplication::applicationDirPath() + QStringLiteral("/config.ini");
    QSettings cfg(cfgPath, QSettings::IniFormat);

    const QString savedPort = cfg.value(QStringLiteral("serial/portName")).toString();
    if (!savedPort.isEmpty()) {
        const int idx = ui->comboPort->findData(savedPort);
        if (idx >= 0)
            ui->comboPort->setCurrentIndex(idx);
    }

    const QString savedBaud = cfg.value(QStringLiteral("serial/baudRate")).toString();
    if (!savedBaud.isEmpty()) {
        const int idx = ui->comboBaud->findText(savedBaud);
        if (idx >= 0)
            ui->comboBaud->setCurrentIndex(idx);
        else
            ui->comboBaud->setCurrentText(savedBaud);
    }

    const QString savedIp = cfg.value(QStringLiteral("tcp/ip")).toString();
    if (!savedIp.isEmpty())
        ui->editPlcIp->setText(savedIp);
    const int savedPortValue = cfg.value(QStringLiteral("tcp/port"), ui->spinPlcPort->value()).toInt();
    ui->spinPlcPort->setValue(savedPortValue);
}

void MainWindow::saveSerialConfig()
{
    const QString cfgPath = QCoreApplication::applicationDirPath() + QStringLiteral("/config.ini");
    QSettings cfg(cfgPath, QSettings::IniFormat);
    cfg.setValue(QStringLiteral("serial/portName"), ui->comboPort->currentData().toString());
    cfg.setValue(QStringLiteral("serial/baudRate"), ui->comboBaud->currentText());
    cfg.sync();
    QMessageBox::information(this, QStringLiteral("保存配置"),
                             QStringLiteral("串口配置已保存到\n%1").arg(cfgPath));
}

void MainWindow::saveTcpConfig()
{
    const QString cfgPath = QCoreApplication::applicationDirPath() + QStringLiteral("/config.ini");
    QSettings cfg(cfgPath, QSettings::IniFormat);
    cfg.setValue(QStringLiteral("tcp/ip"), ui->editPlcIp->text().trimmed());
    cfg.setValue(QStringLiteral("tcp/port"), ui->spinPlcPort->value());
    cfg.sync();
    QMessageBox::information(this, QStringLiteral("保存配置"),
                             QStringLiteral("TCP 配置已保存到\n%1").arg(cfgPath));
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
        clearGaugeDisplays();
        ui->btnSerialToggle->setText(QStringLiteral("关闭串口"));
        ui->labelSerialState->setText(QStringLiteral("串口：已打开（%1）").arg(portName));
        ui->comboPort->setEnabled(false);
        ui->comboBaud->setEnabled(false);
        ui->btnRefreshPorts->setEnabled(false);
    } else {
        m_sendTimer->stop();
        ui->checkAutoSend->setChecked(false);
        clearGaugeDisplays();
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
    writeLogLine(QStringLiteral("[SERIAL_TX_MANUAL] %1").arg(bytesToLogPayload(payload)));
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
    if (!payload.isEmpty()) {
        m_serial->write(payload);
        writeLogLine(QStringLiteral("[SERIAL_TX_AUTO] %1").arg(bytesToLogPayload(payload)));
    }
}

QString MainWindow::bytesToLogPayload(const QByteArray &data) const
{
    const QString ascii = QString::fromLatin1(data);
    return QStringLiteral("HEX[%1] ASCII[%2]")
        .arg(QString::fromLatin1(data.toHex(' ')),
             ascii);
}

void MainWindow::writeLogLine(const QString &line)
{
    const QDate today = QDate::currentDate();
    const QString logsDirPath = QCoreApplication::applicationDirPath() + QStringLiteral("/logs");
    QDir logsDir(logsDirPath);
    if (!logsDir.exists())
        logsDir.mkpath(QStringLiteral("."));

    const QString logFilePath = logsDir.filePath(today.toString(QStringLiteral("yyyy-MM-dd")) + QStringLiteral(".log"));
    QFile file(logFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
        return;

    // 跨天时写入分隔行，便于定位切换点。
    if (m_logDate.isValid() && m_logDate != today) {
        file.write("===== new day =====\n");
    }
    m_logDate = today;

    const QByteArray logLine =
        (QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss.zzz "))
         + line + QLatin1Char('\n'))
            .toUtf8();
    file.write(logLine);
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

void MainWindow::clearGaugeDisplays()
{
    m_serialGaugeBuffer.clear();
    m_nextGaugeLineToFirst = true;
    ui->labelGaugeDial1->setText(QStringLiteral("—"));
    ui->labelGaugeDial2->setText(QStringLiteral("—"));
}

void MainWindow::appendSerialForGaugeParsing(const QByteArray &chunk)
{
    if (chunk.isEmpty())
        return;
    m_serialGaugeBuffer.append(chunk);
    // 每行以 0x0D 结束；单行 20 字节数据 + CR（与 DT10000-000004.5135M 一致）
    static constexpr int kMinDtLineDataBytes = 20;
    static constexpr int kGaugeFieldOffset = 7;
    static constexpr int kGaugeFieldLength = 13;

    while (true) {
        // 去掉第一个 DT 之前的杂字节（如 FA 8E），否则会拼成「乱码+第一行」被判无效，
        // 却仍删到第一个 CR，把整段第一行丢掉，下一行误写入千分表 1，两块表都显示成第二路数值。
        const int dtPos = m_serialGaugeBuffer.indexOf("DT");
        if (dtPos < 0) {
            if (m_serialGaugeBuffer.size() > 256)
                m_serialGaugeBuffer.clear();
            break;
        }
        if (dtPos > 0)
            m_serialGaugeBuffer.remove(0, dtPos);

        const int crPos = m_serialGaugeBuffer.indexOf('\r');
        if (crPos < 0)
            break;

        // CR 应在第 20 个数据字节之后（下标 0..19 为数据，CR 在下标 20）
        if (crPos < kMinDtLineDataBytes) {
            m_serialGaugeBuffer.remove(0, crPos + 1);
            if (m_serialGaugeBuffer.startsWith('\n'))
                m_serialGaugeBuffer.remove(0, 1);
            continue;
        }

        QByteArray line = m_serialGaugeBuffer.left(crPos);
        m_serialGaugeBuffer.remove(0, crPos + 1);
        if (m_serialGaugeBuffer.startsWith('\n'))
            m_serialGaugeBuffer.remove(0, 1);

        if (line.startsWith("DT")) {
            const QByteArray core = line.left(kMinDtLineDataBytes);
            if (core.size() < kMinDtLineDataBytes)
                continue;
            const QByteArray field = core.mid(kGaugeFieldOffset, kGaugeFieldLength);
            const QString text = stripLeadingZerosBeforeDecimal(gaugeFieldToAsciiText(field));
            if (m_nextGaugeLineToFirst) {
                ui->labelGaugeDial1->setText(text);
                m_nextGaugeLineToFirst = false;
            } else {
                ui->labelGaugeDial2->setText(text);
                m_nextGaugeLineToFirst = true;
            }
        }
    }

    if (m_serialGaugeBuffer.size() > 8192)
        m_serialGaugeBuffer.clear();
}

void MainWindow::onSerialReadyRead()
{
    const QByteArray chunk = m_serial->readAll();
    writeLogLine(QStringLiteral("[SERIAL_RX] %1").arg(bytesToLogPayload(chunk)));
    appendSerialForGaugeParsing(chunk);

    if (m_tcp->state() == QAbstractSocket::ConnectedState && m_plcForwardAllowed) {
        m_tcp->write(chunk);
        writeLogLine(QStringLiteral("[TCP_TX_FORWARD] %1").arg(bytesToLogPayload(chunk)));
    }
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
    writeLogLine(QStringLiteral("[TCP_RX] %1").arg(bytesToLogPayload(data)));
    applyPlcForwardGateFromTcp(data);
    writeLogLine(QStringLiteral("[FORWARD_GATE] state=%1").arg(m_plcForwardAllowed ? QStringLiteral("ON")
                                                                                   : QStringLiteral("OFF")));
}

void MainWindow::onTcpError(QAbstractSocket::SocketError)
{
    ui->btnTcpToggle->setEnabled(true);
    if (!m_tcpConnected)
        ui->labelTcpState->setText(QStringLiteral("TCP：连接失败 — %1").arg(m_tcp->errorString()));
}
