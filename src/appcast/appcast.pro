QT       += core gui concurrent
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++20

CONFIG(debug, debug|release) {
    DESTDIR = $$PWD/../../bin/debug
} else {
    DESTDIR = $$PWD/../../bin/release
}


SOURCES += \
    main.cpp \
    castdemo.cpp \

HEADERS += \
    castdemo.h \

FORMS += \


RESOURCES += \



