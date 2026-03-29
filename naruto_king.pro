QT       += core gui widgets multimedia
QT += core gui widgets multimedia multimediawidgets
TARGET = naruto_king
TEMPLATE = app

SOURCES += main.cpp \
    gamewindow.cpp \
    character.cpp \
    skill.cpp \
    healthbar.cpp

HEADERS  += gamewindow.h \
    character.h \
    skill.h \
    healthbar.h

RESOURCES += resources.qrc \
    resources.qrc