QT += testlib
QT -= gui

CONFIG += qt console warn_on depend_includepath testcase
CONFIG -= app_bundle

TEMPLATE = app

SOURCES +=  \
            ../gameboard.cpp \
            ../button.cpp \
            tst_gbtest.cpp

HEADERS += ../gameboard.hh \
            ../button.hh
