/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_main;
    QHBoxLayout *horizontalLayout_top;
    QGroupBox *groupSerial;
    QGridLayout *gridSerial;
    QLabel *labelPort;
    QComboBox *comboPort;
    QPushButton *btnRefreshPorts;
    QLabel *labelBaud;
    QComboBox *comboBaud;
    QLabel *labelDataBits;
    QComboBox *comboDataBits;
    QLabel *labelParity;
    QComboBox *comboParity;
    QLabel *labelStopBits;
    QComboBox *comboStopBits;
    QLabel *labelFlowControl;
    QComboBox *comboFlowControl;
    QPushButton *btnSaveSerialConfig;
    QPushButton *btnSerialToggle;
    QGroupBox *groupPlc;
    QGridLayout *gridPlc;
    QLabel *labelPlcIp;
    QLineEdit *editPlcIp;
    QLabel *labelPlcPort;
    QSpinBox *spinPlcPort;
    QLabel *labelPlcForwardGate;
    QPushButton *btnSaveTcpConfig;
    QPushButton *btnTcpToggle;
    QGroupBox *groupStatus;
    QVBoxLayout *verticalLayout_status;
    QLabel *labelSerialState;
    QLabel *labelTcpState;
    QGroupBox *groupGauges;
    QGridLayout *gridGauges;
    QLabel *labelGauge1;
    QLabel *labelGauge2;
    QLabel *labelGaugeDial1;
    QLabel *labelGaugeDial2;
    QLabel *labelSendTitle;
    QPlainTextEdit *editSend;
    QHBoxLayout *horizontalLayout_send;
    QPushButton *btnSendOnce;
    QCheckBox *checkAutoSend;
    QLabel *labelInterval;
    QSpinBox *spinIntervalMs;
    QLabel *labelHzHint;
    QSpacerItem *horizontalSpacer;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(920, 720);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_main = new QVBoxLayout(centralwidget);
        verticalLayout_main->setObjectName("verticalLayout_main");
        horizontalLayout_top = new QHBoxLayout();
        horizontalLayout_top->setObjectName("horizontalLayout_top");
        groupSerial = new QGroupBox(centralwidget);
        groupSerial->setObjectName("groupSerial");
        gridSerial = new QGridLayout(groupSerial);
        gridSerial->setObjectName("gridSerial");
        labelPort = new QLabel(groupSerial);
        labelPort->setObjectName("labelPort");

        gridSerial->addWidget(labelPort, 0, 0, 1, 1);

        comboPort = new QComboBox(groupSerial);
        comboPort->setObjectName("comboPort");

        gridSerial->addWidget(comboPort, 0, 1, 1, 1);

        btnRefreshPorts = new QPushButton(groupSerial);
        btnRefreshPorts->setObjectName("btnRefreshPorts");

        gridSerial->addWidget(btnRefreshPorts, 0, 2, 1, 1);

        labelBaud = new QLabel(groupSerial);
        labelBaud->setObjectName("labelBaud");

        gridSerial->addWidget(labelBaud, 1, 0, 1, 1);

        comboBaud = new QComboBox(groupSerial);
        comboBaud->addItem(QString());
        comboBaud->addItem(QString());
        comboBaud->addItem(QString());
        comboBaud->addItem(QString());
        comboBaud->addItem(QString());
        comboBaud->addItem(QString());
        comboBaud->addItem(QString());
        comboBaud->addItem(QString());
        comboBaud->setObjectName("comboBaud");

        gridSerial->addWidget(comboBaud, 1, 1, 1, 2);

        labelDataBits = new QLabel(groupSerial);
        labelDataBits->setObjectName("labelDataBits");

        gridSerial->addWidget(labelDataBits, 2, 0, 1, 1);

        comboDataBits = new QComboBox(groupSerial);
        comboDataBits->addItem(QString());
        comboDataBits->addItem(QString());
        comboDataBits->addItem(QString());
        comboDataBits->addItem(QString());
        comboDataBits->setObjectName("comboDataBits");

        gridSerial->addWidget(comboDataBits, 2, 1, 1, 2);

        labelParity = new QLabel(groupSerial);
        labelParity->setObjectName("labelParity");

        gridSerial->addWidget(labelParity, 3, 0, 1, 1);

        comboParity = new QComboBox(groupSerial);
        comboParity->addItem(QString());
        comboParity->addItem(QString());
        comboParity->addItem(QString());
        comboParity->addItem(QString());
        comboParity->addItem(QString());
        comboParity->setObjectName("comboParity");

        gridSerial->addWidget(comboParity, 3, 1, 1, 2);

        labelStopBits = new QLabel(groupSerial);
        labelStopBits->setObjectName("labelStopBits");

        gridSerial->addWidget(labelStopBits, 4, 0, 1, 1);

        comboStopBits = new QComboBox(groupSerial);
        comboStopBits->addItem(QString());
        comboStopBits->addItem(QString());
        comboStopBits->addItem(QString());
        comboStopBits->setObjectName("comboStopBits");

        gridSerial->addWidget(comboStopBits, 4, 1, 1, 2);

        labelFlowControl = new QLabel(groupSerial);
        labelFlowControl->setObjectName("labelFlowControl");

        gridSerial->addWidget(labelFlowControl, 5, 0, 1, 1);

        comboFlowControl = new QComboBox(groupSerial);
        comboFlowControl->addItem(QString());
        comboFlowControl->addItem(QString());
        comboFlowControl->addItem(QString());
        comboFlowControl->setObjectName("comboFlowControl");

        gridSerial->addWidget(comboFlowControl, 5, 1, 1, 2);

        btnSaveSerialConfig = new QPushButton(groupSerial);
        btnSaveSerialConfig->setObjectName("btnSaveSerialConfig");

        gridSerial->addWidget(btnSaveSerialConfig, 6, 0, 1, 3);

        btnSerialToggle = new QPushButton(groupSerial);
        btnSerialToggle->setObjectName("btnSerialToggle");

        gridSerial->addWidget(btnSerialToggle, 7, 0, 1, 3);


        horizontalLayout_top->addWidget(groupSerial);

        groupPlc = new QGroupBox(centralwidget);
        groupPlc->setObjectName("groupPlc");
        gridPlc = new QGridLayout(groupPlc);
        gridPlc->setObjectName("gridPlc");
        labelPlcIp = new QLabel(groupPlc);
        labelPlcIp->setObjectName("labelPlcIp");

        gridPlc->addWidget(labelPlcIp, 0, 0, 1, 1);

        editPlcIp = new QLineEdit(groupPlc);
        editPlcIp->setObjectName("editPlcIp");

        gridPlc->addWidget(editPlcIp, 0, 1, 1, 1);

        labelPlcPort = new QLabel(groupPlc);
        labelPlcPort->setObjectName("labelPlcPort");

        gridPlc->addWidget(labelPlcPort, 1, 0, 1, 1);

        spinPlcPort = new QSpinBox(groupPlc);
        spinPlcPort->setObjectName("spinPlcPort");
        spinPlcPort->setMinimum(1);
        spinPlcPort->setMaximum(65535);
        spinPlcPort->setValue(502);

        gridPlc->addWidget(spinPlcPort, 1, 1, 1, 1);

        labelPlcForwardGate = new QLabel(groupPlc);
        labelPlcForwardGate->setObjectName("labelPlcForwardGate");
        labelPlcForwardGate->setWordWrap(true);

        gridPlc->addWidget(labelPlcForwardGate, 2, 0, 1, 2);

        btnSaveTcpConfig = new QPushButton(groupPlc);
        btnSaveTcpConfig->setObjectName("btnSaveTcpConfig");

        gridPlc->addWidget(btnSaveTcpConfig, 3, 0, 1, 2);

        btnTcpToggle = new QPushButton(groupPlc);
        btnTcpToggle->setObjectName("btnTcpToggle");

        gridPlc->addWidget(btnTcpToggle, 4, 0, 1, 2);


        horizontalLayout_top->addWidget(groupPlc);

        groupStatus = new QGroupBox(centralwidget);
        groupStatus->setObjectName("groupStatus");
        verticalLayout_status = new QVBoxLayout(groupStatus);
        verticalLayout_status->setObjectName("verticalLayout_status");
        labelSerialState = new QLabel(groupStatus);
        labelSerialState->setObjectName("labelSerialState");

        verticalLayout_status->addWidget(labelSerialState);

        labelTcpState = new QLabel(groupStatus);
        labelTcpState->setObjectName("labelTcpState");

        verticalLayout_status->addWidget(labelTcpState);


        horizontalLayout_top->addWidget(groupStatus);


        verticalLayout_main->addLayout(horizontalLayout_top);

        groupGauges = new QGroupBox(centralwidget);
        groupGauges->setObjectName("groupGauges");
        gridGauges = new QGridLayout(groupGauges);
        gridGauges->setObjectName("gridGauges");
        gridGauges->setHorizontalSpacing(24);
        gridGauges->setVerticalSpacing(8);
        labelGauge1 = new QLabel(groupGauges);
        labelGauge1->setObjectName("labelGauge1");
        labelGauge1->setAlignment(Qt::AlignHCenter|Qt::AlignBottom);
        labelGauge1->setStyleSheet(QString::fromUtf8("font-weight: 600; font-size: 11pt; color: #2c3e50;"));

        gridGauges->addWidget(labelGauge1, 0, 0, 1, 1);

        labelGauge2 = new QLabel(groupGauges);
        labelGauge2->setObjectName("labelGauge2");
        labelGauge2->setAlignment(Qt::AlignHCenter|Qt::AlignBottom);
        labelGauge2->setStyleSheet(QString::fromUtf8("font-weight: 600; font-size: 11pt; color: #2c3e50;"));

        gridGauges->addWidget(labelGauge2, 0, 1, 1, 1);

        labelGaugeDial1 = new QLabel(groupGauges);
        labelGaugeDial1->setObjectName("labelGaugeDial1");
        labelGaugeDial1->setMinimumSize(QSize(200, 200));
        labelGaugeDial1->setMaximumSize(QSize(200, 200));
        labelGaugeDial1->setAlignment(Qt::AlignCenter);
        labelGaugeDial1->setWordWrap(true);

        gridGauges->addWidget(labelGaugeDial1, 1, 0, 1, 1);

        labelGaugeDial2 = new QLabel(groupGauges);
        labelGaugeDial2->setObjectName("labelGaugeDial2");
        labelGaugeDial2->setMinimumSize(QSize(200, 200));
        labelGaugeDial2->setMaximumSize(QSize(200, 200));
        labelGaugeDial2->setAlignment(Qt::AlignCenter);
        labelGaugeDial2->setWordWrap(true);

        gridGauges->addWidget(labelGaugeDial2, 1, 1, 1, 1);


        verticalLayout_main->addWidget(groupGauges);

        labelSendTitle = new QLabel(centralwidget);
        labelSendTitle->setObjectName("labelSendTitle");

        verticalLayout_main->addWidget(labelSendTitle);

        editSend = new QPlainTextEdit(centralwidget);
        editSend->setObjectName("editSend");

        verticalLayout_main->addWidget(editSend);

        horizontalLayout_send = new QHBoxLayout();
        horizontalLayout_send->setObjectName("horizontalLayout_send");
        btnSendOnce = new QPushButton(centralwidget);
        btnSendOnce->setObjectName("btnSendOnce");

        horizontalLayout_send->addWidget(btnSendOnce);

        checkAutoSend = new QCheckBox(centralwidget);
        checkAutoSend->setObjectName("checkAutoSend");

        horizontalLayout_send->addWidget(checkAutoSend);

        labelInterval = new QLabel(centralwidget);
        labelInterval->setObjectName("labelInterval");

        horizontalLayout_send->addWidget(labelInterval);

        spinIntervalMs = new QSpinBox(centralwidget);
        spinIntervalMs->setObjectName("spinIntervalMs");
        spinIntervalMs->setMinimum(10);
        spinIntervalMs->setMaximum(600000);
        spinIntervalMs->setSingleStep(10);
        spinIntervalMs->setValue(1000);

        horizontalLayout_send->addWidget(spinIntervalMs);

        labelHzHint = new QLabel(centralwidget);
        labelHzHint->setObjectName("labelHzHint");

        horizontalLayout_send->addWidget(labelHzHint);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_send->addItem(horizontalSpacer);


        verticalLayout_main->addLayout(horizontalLayout_send);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\344\270\262\345\217\243\350\260\203\350\257\225\344\270\216 PLC \350\275\254\345\217\221", nullptr));
        groupSerial->setTitle(QCoreApplication::translate("MainWindow", "\344\270\262\345\217\243", nullptr));
        labelPort->setText(QCoreApplication::translate("MainWindow", "\347\253\257\345\217\243", nullptr));
        btnRefreshPorts->setText(QCoreApplication::translate("MainWindow", "\345\210\267\346\226\260", nullptr));
        labelBaud->setText(QCoreApplication::translate("MainWindow", "\346\263\242\347\211\271\347\216\207", nullptr));
        comboBaud->setItemText(0, QCoreApplication::translate("MainWindow", "9600", nullptr));
        comboBaud->setItemText(1, QCoreApplication::translate("MainWindow", "19200", nullptr));
        comboBaud->setItemText(2, QCoreApplication::translate("MainWindow", "38400", nullptr));
        comboBaud->setItemText(3, QCoreApplication::translate("MainWindow", "57600", nullptr));
        comboBaud->setItemText(4, QCoreApplication::translate("MainWindow", "115200", nullptr));
        comboBaud->setItemText(5, QCoreApplication::translate("MainWindow", "230400", nullptr));
        comboBaud->setItemText(6, QCoreApplication::translate("MainWindow", "460800", nullptr));
        comboBaud->setItemText(7, QCoreApplication::translate("MainWindow", "921600", nullptr));

        labelDataBits->setText(QCoreApplication::translate("MainWindow", "\346\225\260\346\215\256\344\275\215", nullptr));
        comboDataBits->setItemText(0, QCoreApplication::translate("MainWindow", "5", nullptr));
        comboDataBits->setItemText(1, QCoreApplication::translate("MainWindow", "6", nullptr));
        comboDataBits->setItemText(2, QCoreApplication::translate("MainWindow", "7", nullptr));
        comboDataBits->setItemText(3, QCoreApplication::translate("MainWindow", "8", nullptr));

        labelParity->setText(QCoreApplication::translate("MainWindow", "\346\240\241\351\252\214\344\275\215", nullptr));
        comboParity->setItemText(0, QCoreApplication::translate("MainWindow", "None", nullptr));
        comboParity->setItemText(1, QCoreApplication::translate("MainWindow", "Even", nullptr));
        comboParity->setItemText(2, QCoreApplication::translate("MainWindow", "Odd", nullptr));
        comboParity->setItemText(3, QCoreApplication::translate("MainWindow", "Mark", nullptr));
        comboParity->setItemText(4, QCoreApplication::translate("MainWindow", "Space", nullptr));

        labelStopBits->setText(QCoreApplication::translate("MainWindow", "\345\201\234\346\255\242\344\275\215", nullptr));
        comboStopBits->setItemText(0, QCoreApplication::translate("MainWindow", "1", nullptr));
        comboStopBits->setItemText(1, QCoreApplication::translate("MainWindow", "1.5", nullptr));
        comboStopBits->setItemText(2, QCoreApplication::translate("MainWindow", "2", nullptr));

        labelFlowControl->setText(QCoreApplication::translate("MainWindow", "\346\265\201\346\216\247", nullptr));
        comboFlowControl->setItemText(0, QCoreApplication::translate("MainWindow", "None", nullptr));
        comboFlowControl->setItemText(1, QCoreApplication::translate("MainWindow", "RTS/CTS", nullptr));
        comboFlowControl->setItemText(2, QCoreApplication::translate("MainWindow", "XON/XOFF", nullptr));

        btnSaveSerialConfig->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\344\270\262\345\217\243\351\205\215\347\275\256", nullptr));
        btnSerialToggle->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\344\270\262\345\217\243", nullptr));
        groupPlc->setTitle(QCoreApplication::translate("MainWindow", "PLC\357\274\210TCP \346\234\215\345\212\241\347\253\257\357\274\211", nullptr));
        labelPlcIp->setText(QCoreApplication::translate("MainWindow", "IP", nullptr));
        editPlcIp->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\276\213\345\246\202 192.168.1.10", nullptr));
        labelPlcPort->setText(QCoreApplication::translate("MainWindow", "\347\253\257\345\217\243", nullptr));
        labelPlcForwardGate->setText(QCoreApplication::translate("MainWindow", "PLC \346\216\247\345\210\266\357\274\232\346\234\252\350\277\236\346\216\245\357\274\2100x01=\350\275\254\345\217\221 DT \345\271\266\345\256\232\346\227\266\345\217\221\351\200\201\357\274\2330x00=\345\205\250\351\203\250\345\201\234\346\255\242\357\274\211", nullptr));
        btnSaveTcpConfig->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230 TCP \351\205\215\347\275\256", nullptr));
        btnTcpToggle->setText(QCoreApplication::translate("MainWindow", "\350\277\236\346\216\245 PLC", nullptr));
        groupStatus->setTitle(QCoreApplication::translate("MainWindow", "\347\212\266\346\200\201", nullptr));
        labelSerialState->setText(QCoreApplication::translate("MainWindow", "\344\270\262\345\217\243\357\274\232\346\234\252\346\211\223\345\274\200", nullptr));
        labelTcpState->setText(QCoreApplication::translate("MainWindow", "TCP\357\274\232\346\234\252\350\277\236\346\216\245", nullptr));
        groupGauges->setTitle(QCoreApplication::translate("MainWindow", "\345\215\203\345\210\206\350\241\250\350\257\273\346\225\260\357\274\210\344\273\205 DT \346\265\213\351\207\217\350\241\214\357\274\233\345\277\275\347\225\245 ST \347\212\266\346\200\201\350\241\214\343\200\202DT \344\273\245\345\233\236\350\275\246 0x0D \347\273\223\345\260\276\357\274\214\347\254\254 8\357\275\23620 \345\255\227\350\212\202\344\270\272\346\265\213\351\207\217\345\200\274\357\274\214\351\246\226\350\241\214\342\206\222\350\241\250 1\343\200\201\346\254\241\350\241\214\342\206\222\350\241\250 2\357\274\233\350\275\254\345\217\221 PLC \344\272\246\344\273\205 DT\357\274\211", nullptr));
        labelGauge1->setText(QCoreApplication::translate("MainWindow", "\345\215\203\345\210\206\350\241\250 1", nullptr));
        labelGauge2->setText(QCoreApplication::translate("MainWindow", "\345\215\203\345\210\206\350\241\250 2", nullptr));
        labelGaugeDial1->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        labelGaugeDial2->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        labelSendTitle->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201\345\214\272\357\274\210ASCII \346\226\207\346\234\254\345\217\221\351\200\201\357\274\211", nullptr));
        editSend->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\273\205\347\224\250\344\272\216\343\200\214\347\253\213\345\215\263\345\217\221\351\200\201\343\200\215\357\274\233\345\256\232\346\227\266\345\217\221\351\200\201\357\274\210\345\220\253 PLC \345\217\221 0x01\357\274\211\345\233\272\345\256\232\344\270\272 DR1FF0000\\r", nullptr));
        btnSendOnce->setText(QCoreApplication::translate("MainWindow", "\347\253\213\345\215\263\345\217\221\351\200\201", nullptr));
        checkAutoSend->setText(QCoreApplication::translate("MainWindow", "\345\256\232\346\227\266\345\217\221\351\200\201", nullptr));
        labelInterval->setText(QCoreApplication::translate("MainWindow", "\351\227\264\351\232\224(ms)", nullptr));
        labelHzHint->setText(QCoreApplication::translate("MainWindow", "\357\274\210\347\272\246 1.0 Hz\357\274\211", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
