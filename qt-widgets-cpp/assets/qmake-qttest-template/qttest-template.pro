QT += core testlib widgets

CONFIG += testcase c++17 console
CONFIG -= app_bundle

TEMPLATE = app
TARGET = {{TEST_TARGET}}

SOURCES += \
    tst_widget_feature.cpp \
    {{SRC_UNDER_TEST}}

HEADERS += \
    {{HEADER_UNDER_TEST}}
