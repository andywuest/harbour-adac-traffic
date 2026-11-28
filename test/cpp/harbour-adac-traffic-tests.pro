QT += testlib network
QT -= gui

CONFIG += console testcase c++11
CONFIG -= app_bundle

DEFINES += UNIT_TEST

TEMPLATE = app
TARGET = tst_decompressgzip

INCLUDEPATH += $$PWD/../../src

SOURCES += \
    $$PWD/tst_decompressgzip.cpp \
    $$PWD/../../src/adacbackend.cpp

HEADERS += \
    $$PWD/../../src/adacbackend.h \
    $$PWD/../../src/constants.h

LIBS += -lz
