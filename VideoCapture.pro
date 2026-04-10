QT +=  core gui widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# INCLUDEPATH += $$PWD/../opencv/build/include
# INCLUDEPATH += C:\Users\bmgan\OneDrive\Documents\Bharath\opencv\build\include

# CONFIG(debug, debug|release) {
#     LIBS += -LC:\Users\bmgan\OneDrive\Documents\Bharath\opencv\build\x64\vc16\lib
#             -lopencv_world4120d

# } else {
#     LIBS += -LC:\Users\bmgan\OneDrive\Documents\Bharath\opencv\build\x64\vc16\lib
#             -lopencv_world4120
# }
INCLUDEPATH += C:/Users/bmgan/OneDrive/Documents/Bharath/opencv/build/include

CONFIG(debug, debug|release) {
    LIBS += -LC:/Users/bmgan/OneDrive/Documents/Bharath/opencv/build/x64/vc16/lib \
            -lopencv_world4120d
} else {
    LIBS += -LC:/Users/bmgan/OneDrive/Documents/Bharath/opencv/build/x64/vc16/lib \
            -lopencv_world4120
}


SOURCES += \
    capturethread.cpp \
    framequeue.cpp \
    main.cpp \
    mainwindow.cpp \
    writerthread.cpp

HEADERS += \
    capturethread.h \
    framequeue.h \
    mainwindow.h \
    writerthread.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
