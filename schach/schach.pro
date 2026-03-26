\QT       += core gui network svg svgwidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets network svg svgwidgets


CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    widget.cpp \
    network.cpp \
    logic/src/board.cpp \
    logic/src/game_logic.cpp \
    logic/src/move_validation.cpp \
    logic/src/minimax.cpp \
    shared/chess_types.cpp \
    game_handler.cpp \
    udpBc.cpp

HEADERS += \
    widget.hpp \
    network.hpp \
    "logic/include/board.hpp" \
    "logic/include/game_logic.hpp" \
    "logic/include/move_validation.hpp" \
    "logic/include/minimax.hpp"\
    "logic/include/piece_square_tables.hpp"\
    shared/chess_types.hpp \
    game_handler.hpp \
    udpBc.hpp

INCLUDEPATH += "logic/include" shared

FORMS += \
    widget.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    pieces/resources.qrc
