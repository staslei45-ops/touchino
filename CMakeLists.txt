cmake_minimum_required(VERSION 3.16)
project(touchino LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Core Gui Qml Quick QuickControls2 REQUIRED)

qt_add_executable(touchino
    src/main.cpp
    src/backend.cpp
    src/backend.h
)

qt_add_qml_module(touchino
    URI Touchino
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/CodeEditor.qml
        qml/LibraryManager.qml
        qml/SerialMonitor.qml
    RESOURCES
        libraries.txt
)

target_link_libraries(touchino PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
)

install(TARGETS touchino
    RUNTIME DESTINATION bin
)
