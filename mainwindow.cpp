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
/// PLC 启动定时发送时固定下发的 U-WAVE 读数命令（不读发送区）。
constexpr char kPlcAutoSendPayload[] = "DR1FF0000\r";

QByteArray plcAutoSendPayload()
{
    return QByteArray(kPlcAutoSendPayload);
}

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

QSerialPort::DataBits dataBitsFromText(const QString &text)
{
    if (text == QStringLiteral("5"))
        return QSerialPort::Data5;
    if (text == QStringLiteral("6"))
        return QSerialPort::Data6;
    if (text == QStringLiteral("7"))
        return QSerialPort::Data7;
    return QSerialPort::Data8;
}

QSerialPort::Parity parityFromText(const QString &text)
{
    if (text == QStringLiteral("Even"))
        return QSerialPort::EvenParity;
    if (text == QStringLiteral("Odd"))
        return QSerialPort::OddParity;
    if (text == QStringLiteral("Mark"))
        return QSerialPort::MarkParity;
    if (text == QStringLiteral("Space"))
        return QSerialPort::SpaceParity;
    return QSerialPort::NoParity;
}

QSerialPort::StopBits stopBitsFromText(const QString &text)
{
    if (text == QStringLiteral("1.5"))
        return QSerialPort::OneAndHalfStop;
    if (text == QStringLiteral("2"))
        return QSerialPort::TwoStop;
    return QSerialPort::OneStop;
}

QSerialPort::FlowControl flowControlFromText(const QString &text)
{
    if (text == QStringLiteral("RTS/CTS"))
        return QSerialPort::HardwareControl;
    if (text == QStringLiteral("XON/XOFF"))
        return QSerialPort::SoftwareControl;
    return QSerialPort::NoFlowControl;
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

/// 将发送区里的常见反斜杠转义（\r \n \t \\）转换为真实字符。
QString unescapeSendText(const QString &text)
{
    QString out;
    out.reserve(text.size());
    for (int i = 0; i < text.size(); ++i) {
        const QChar ch = text.at(i);
        if (ch != QLatin1Char('\\') || i + 1 >= text.size()) {
            out.append(ch);
            continue;
        }

        const QChar next = text.at(i + 1);
        if (next == QLatin1Char('r')) {
            out.append(QLatin1Char('\r'));
            ++i;
        } else if (next == QLatin1Char('n')) {
            out.append(QLatin1Char('\n'));
            ++i;
        } else if (next == QLatin1Char('t')) {
            out.append(QLatin1Char('\t'));
            ++i;
        } else if (next == QLatin1Char('\\')) {
            out.append(QLatin1Char('\\'));
            ++i;
        } else {
            // 非约定转义保持原样：例如 \x、\0 等。
            out.append(ch);
        }
    }
    return out;
}

QByteArray trimSerialLineEdges(QByteArray line)
{
    while (!line.isEmpty() && (line.back() == '\0' || line.back() == ' '))
        line.chop(1);
    while (!line.isEmpty() && (line.front() == '\0' || line.front() == ' '))
        line.remove(0, 1);
    return line;
}

/// 从 DT 行提取表值（按字节位 8~20）。
bool parseGaugeValueFromDtLine(const QByteArray &lineBytes, QString *outText)
{
    if (!outText)
        return false;

    const QByteArray line = trimSerialLineEdges(lineBytes);
    if (!line.startsWith("DT"))
        return false;

    static constexpr int kMinDtLineDataBytes = 20;
    static constexpr int kGaugeFieldOffset = 7;
    static constexpr int kGaugeFieldLength = 13;
    if (line.size() < kMinDtLineDataBytes)
        return false;

    const QByteArray core = line.left(kMinDtLineDataBytes);
    const QByteArray field = core.mid(kGaugeFieldOffset, kGaugeFieldLength);
    *outText = stripLeadingZerosBeforeDecimal(gaugeFieldToAsciiText(field));
    return !outText->isEmpty();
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
    ui->comboDataBits->setCurrentText(QStringLiteral("8"));
    ui->comboParity->setCurrentText(QStringLiteral("None"));
    ui->comboStopBits->setCurrentText(QStringLiteral("1"));
    ui->comboFlowControl->setCurrentText(QStringLiteral("None"));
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
    const QString savedDataBits = cfg.value(QStringLiteral("serial/dataBits"), QStringLiteral("8")).toString();
    {
        const int idx = ui->comboDataBits->findText(savedDataBits);
        if (idx >= 0)
            ui->comboDataBits->setCurrentIndex(idx);
    }
    const QString savedParity = cfg.value(QStringLiteral("serial/parity"), QStringLiteral("None")).toString();
    {
        const int idx = ui->comboParity->findText(savedParity);
        if (idx >= 0)
            ui->comboParity->setCurrentIndex(idx);
    }
    const QString savedStopBits = cfg.value(QStringLiteral("serial/stopBits"), QStringLiteral("1")).toString();
    {
        const int idx = ui->comboStopBits->findText(savedStopBits);
        if (idx >= 0)
            ui->comboStopBits->setCurrentIndex(idx);
    }
    const QString savedFlowControl = cfg.value(QStringLiteral("serial/flowControl"), QStringLiteral("None")).toString();
    {
        const int idx = ui->comboFlowControl->findText(savedFlowControl);
        if (idx >= 0)
            ui->comboFlowControl->setCurrentIndex(idx);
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
    cfg.setValue(QStringLiteral("serial/dataBits"), ui->comboDataBits->currentText());
    cfg.setValue(QStringLiteral("serial/parity"), ui->comboParity->currentText());
    cfg.setValue(QStringLiteral("serial/stopBits"), ui->comboStopBits->currentText());
    cfg.setValue(QStringLiteral("serial/flowControl"), ui->comboFlowControl->currentText());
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
        m_serial->setDataBits(dataBitsFromText(ui->comboDataBits->currentText()));
        m_serial->setParity(parityFromText(ui->comboParity->currentText()));
        m_serial->setStopBits(stopBitsFromText(ui->comboStopBits->currentText()));
        m_serial->setFlowControl(flowControlFromText(ui->comboFlowControl->currentText()));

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
        ui->comboDataBits->setEnabled(false);
        ui->comboParity->setEnabled(false);
        ui->comboStopBits->setEnabled(false);
        ui->comboFlowControl->setEnabled(false);
        ui->btnRefreshPorts->setEnabled(false);
        if (m_plcForwardAllowed)
            setTimedSendEnabled(true);
    } else {
        setTimedSendEnabled(false);
        clearGaugeDisplays();
        m_serial->close();
        m_serialOpen = false;
        ui->btnSerialToggle->setText(QStringLiteral("打开串口"));
        ui->labelSerialState->setText(QStringLiteral("串口：未打开"));
        ui->comboPort->setEnabled(true);
        ui->comboBaud->setEnabled(true);
        ui->comboDataBits->setEnabled(true);
        ui->comboParity->setEnabled(true);
        ui->comboStopBits->setEnabled(true);
        ui->comboFlowControl->setEnabled(true);
        ui->btnRefreshPorts->setEnabled(true);
    }
}

QByteArray MainWindow::buildSendPayload() const
{
    // 发送区按 ASCII/Latin-1 逐字节发送，超出范围字符会退化为 '?'。
    const QString normalized = unescapeSendText(ui->editSend->toPlainText());
    return normalized.toLatin1();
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

void MainWindow::setTimedSendEnabled(bool enabled)
{
    if (enabled) {
        if (!m_serialOpen) {
            writeLogLine(QStringLiteral("[PLC_AUTO_SEND] skip: serial not open"));
            ui->checkAutoSend->blockSignals(true);
            ui->checkAutoSend->setChecked(false);
            ui->checkAutoSend->blockSignals(false);
            m_sendTimer->stop();
            return;
        }
        ui->checkAutoSend->blockSignals(true);
        ui->checkAutoSend->setChecked(true);
        ui->checkAutoSend->blockSignals(false);
        m_sendTimer->start(ui->spinIntervalMs->value());
        writeLogLine(QStringLiteral("[AUTO_SEND] ON %1 interval=%2 ms")
                         .arg(bytesToLogPayload(plcAutoSendPayload()))
                         .arg(ui->spinIntervalMs->value()));
        sendPlcAutoReadCommand();
    } else {
        m_sendTimer->stop();
        ui->checkAutoSend->blockSignals(true);
        ui->checkAutoSend->setChecked(false);
        ui->checkAutoSend->blockSignals(false);
        writeLogLine(QStringLiteral("[AUTO_SEND] OFF"));
    }
}

void MainWindow::onAutoSendToggled(bool on)
{
    if (on && !m_serialOpen) {
        ui->checkAutoSend->setChecked(false);
        QMessageBox::information(this, QStringLiteral("定时发送"), QStringLiteral("请先打开串口。"));
        return;
    }
    setTimedSendEnabled(on);
}

void MainWindow::onSendIntervalMsChanged(int ms)
{
    updateIntervalHint(ui->labelHzHint, ms);
    if (m_sendTimer->isActive())
        m_sendTimer->start(ms);
}

void MainWindow::sendPlcAutoReadCommand()
{
    if (!m_serialOpen)
        return;
    const QByteArray payload = plcAutoSendPayload();
    m_serial->write(payload);
    writeLogLine(QStringLiteral("[SERIAL_TX_AUTO] %1").arg(bytesToLogPayload(payload)));
}

void MainWindow::onAutoSendTick()
{
    sendPlcAutoReadCommand();
}

QString MainWindow::bytesToLogPayload(const QByteArray &data) const
{
    return QStringLiteral("ASCII[%1]").arg(QString::fromLatin1(data));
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
            QStringLiteral("PLC 控制：未连接（0x01=允许转发 DT 并启动定时发送；0x00=停止转发并停止定时发送）"));
        return;
    }
    if (m_plcForwardAllowed) {
        ui->labelPlcForwardGate->setText(
            QStringLiteral("PLC 控制：运行中（已收 0x01）— 转发 DT 到 PLC，定时发送已启动"));
    } else {
        ui->labelPlcForwardGate->setText(
            QStringLiteral("PLC 控制：已停止（等待 0x01；收到 0x00 将停止转发与定时发送）"));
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
            setTimedSendEnabled(true);
        } else if (b == 0x00) {
            if (m_plcForwardAllowed)
                changed = true;
            m_plcForwardAllowed = false;
            setTimedSendEnabled(false);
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

QByteArray MainWindow::processSerialReceivedChunk(const QByteArray &chunk)
{
    QByteArray dtForwardPayload;
    if (chunk.isEmpty())
        return dtForwardPayload;

    m_serialGaugeBuffer.append(chunk);

    while (true) {
        const int crPos = m_serialGaugeBuffer.indexOf('\r');
        const int lfPos = m_serialGaugeBuffer.indexOf('\n');
        int eolPos = -1;
        if (crPos >= 0 && lfPos >= 0)
            eolPos = qMin(crPos, lfPos);
        else if (crPos >= 0)
            eolPos = crPos;
        else if (lfPos >= 0)
            eolPos = lfPos;
        if (eolPos < 0)
            break;

        const char eolChar = m_serialGaugeBuffer.at(eolPos);
        QByteArray line = m_serialGaugeBuffer.left(eolPos);
        m_serialGaugeBuffer.remove(0, eolPos + 1);
        if (!m_serialGaugeBuffer.isEmpty()
            && ((m_serialGaugeBuffer.front() == '\r' && eolPos == lfPos)
                || (m_serialGaugeBuffer.front() == '\n' && eolPos == crPos))) {
            m_serialGaugeBuffer.remove(0, 1);
        }

        const QByteArray trimmed = trimSerialLineEdges(line);
        if (trimmed.startsWith("ST") || !trimmed.startsWith("DT"))
            continue;

        dtForwardPayload.append(line);
        dtForwardPayload.append(eolChar);

        QString text;
        if (!parseGaugeValueFromDtLine(line, &text))
            continue;

        if (m_nextGaugeLineToFirst) {
            ui->labelGaugeDial1->setText(text);
            m_nextGaugeLineToFirst = false;
        } else {
            ui->labelGaugeDial2->setText(text);
            m_nextGaugeLineToFirst = true;
        }
    }

    if (m_serialGaugeBuffer.size() > 8192)
        m_serialGaugeBuffer.clear();

    return dtForwardPayload;
}

void MainWindow::onSerialReadyRead()
{
    const QByteArray chunk = m_serial->readAll();
    writeLogLine(QStringLiteral("[SERIAL_RX] %1").arg(bytesToLogPayload(chunk)));
    const QByteArray dtForwardPayload = processSerialReceivedChunk(chunk);

    if (m_tcp->state() == QAbstractSocket::ConnectedState && m_plcForwardAllowed
        && !dtForwardPayload.isEmpty()) {
        m_tcp->write(dtForwardPayload);
        writeLogLine(QStringLiteral("[TCP_TX_FORWARD_DT] %1").arg(bytesToLogPayload(dtForwardPayload)));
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
    setTimedSendEnabled(false);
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
    setTimedSendEnabled(false);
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
