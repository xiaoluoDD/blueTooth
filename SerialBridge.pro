QT += core gui widgets serialport network

CONFIG += c++17
CONFIG -= app_bundle

SOURCES += \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    mainwindow.h

FORMS += \
    mainwindow.ui

TARGET = SerialBridge
TEMPLATE = app
