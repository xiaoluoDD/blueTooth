/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QSize>
#include <QtCore/QString>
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
    QPushButton *btnSerialToggle;
    QGroupBox *groupPlc;
    QGridLayout *gridPlc;
    QLabel *labelPlcIp;
    QLineEdit *editPlcIp;
    QLabel *labelPlcPort;
    QSpinBox *spinPlcPort;
    QLabel *labelPlcForwardGate;
    QPushButton *btnTcpToggle;
    QGroupBox *groupStatus;
    QVBoxLayout *verticalLayout_status;
    QLabel *labelSerialState;
    QLabel *labelTcpState;
    QLabel *labelReceiveTitle;
    QPlainTextEdit *editReceive;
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
    QPushButton *btnClearReceive;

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

        btnSerialToggle = new QPushButton(groupSerial);
        btnSerialToggle->setObjectName("btnSerialToggle");

        gridSerial->addWidget(btnSerialToggle, 2, 0, 1, 3);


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

        btnTcpToggle = new QPushButton(groupPlc);
        btnTcpToggle->setObjectName("btnTcpToggle");

        gridPlc->addWidget(btnTcpToggle, 3, 0, 1, 2);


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

        labelReceiveTitle = new QLabel(centralwidget);
        labelReceiveTitle->setObjectName("labelReceiveTitle");

        verticalLayout_main->addWidget(labelReceiveTitle);

        editReceive = new QPlainTextEdit(centralwidget);
        editReceive->setObjectName("editReceive");
        editReceive->setReadOnly(true);

        verticalLayout_main->addWidget(editReceive);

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

        btnClearReceive = new QPushButton(centralwidget);
        btnClearReceive->setObjectName("btnClearReceive");

        horizontalLayout_send->addWidget(btnClearReceive);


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

        btnSerialToggle->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\344\270\262\345\217\243", nullptr));
        groupPlc->setTitle(QCoreApplication::translate("MainWindow", "PLC\357\274\210TCP \346\234\215\345\212\241\347\253\257\357\274\211", nullptr));
        labelPlcIp->setText(QCoreApplication::translate("MainWindow", "IP", nullptr));
        editPlcIp->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\276\213\345\246\202 192.168.1.10", nullptr));
        labelPlcPort->setText(QCoreApplication::translate("MainWindow", "\347\253\257\345\217\243", nullptr));
        labelPlcForwardGate->setText(QCoreApplication::translate("MainWindow", "\350\275\254\345\217\221\351\227\250\346\216\247\357\274\232\346\234\252\350\277\236\346\216\245 PLC", nullptr));
        btnTcpToggle->setText(QCoreApplication::translate("MainWindow", "\350\277\236\346\216\245 PLC", nullptr));
        groupStatus->setTitle(QCoreApplication::translate("MainWindow", "\347\212\266\346\200\201", nullptr));
        labelSerialState->setText(QCoreApplication::translate("MainWindow", "\344\270\262\345\217\243\357\274\232\346\234\252\346\211\223\345\274\200", nullptr));
        labelTcpState->setText(QCoreApplication::translate("MainWindow", "TCP\357\274\232\346\234\252\350\277\236\346\216\245", nullptr));
        labelReceiveTitle->setText(QCoreApplication::translate("MainWindow", "\346\216\245\346\224\266\345\214\272", nullptr));
        editReceive->setPlaceholderText(QCoreApplication::translate("MainWindow", "\344\270\262\345\217\243\346\224\266\345\210\260\347\232\204\346\225\260\346\215\256\345\260\206\346\230\276\347\244\272\345\234\250\350\277\231\351\207\214\342\200\246", nullptr));
        groupGauges->setTitle(QCoreApplication::translate("MainWindow", "Dial gauges (DT lines end with CR; bytes 8~20 per line; line1/line2)", nullptr));
        labelGauge1->setText(QCoreApplication::translate("MainWindow", "Gauge 1", nullptr));
        labelGauge2->setText(QCoreApplication::translate("MainWindow", "Gauge 2", nullptr));
        labelGaugeDial1->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        labelGaugeDial2->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        labelSendTitle->setText(QCoreApplication::translate("MainWindow", "\345\217\221\351\200\201\345\214\272\357\274\210\345\217\257\346\211\213\345\212\250\350\276\223\345\205\245\350\257\267\346\261\202\346\214\207\344\273\244\357\274\211", nullptr));
        editSend->setPlaceholderText(QCoreApplication::translate("MainWindow", "\350\276\223\345\205\245\350\246\201\345\217\221\351\200\201\345\210\260\344\270\262\345\217\243\347\232\204\345\206\205\345\256\271\342\200\246", nullptr));
        btnSendOnce->setText(QCoreApplication::translate("MainWindow", "\347\253\213\345\215\263\345\217\221\351\200\201", nullptr));
        checkAutoSend->setText(QCoreApplication::translate("MainWindow", "\345\256\232\346\227\266\345\217\221\351\200\201", nullptr));
        labelInterval->setText(QCoreApplication::translate("MainWindow", "\351\227\264\351\232\224(ms)", nullptr));
        labelHzHint->setText(QCoreApplication::translate("MainWindow", "\357\274\210\347\272\246 1.0 Hz\357\274\211", nullptr));
        btnClearReceive->setText(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272\346\216\245\346\224\266", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
