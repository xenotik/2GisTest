cmake_minimum_required(VERSION 3.16)

project(2gisTest LANGUAGES CXX)

if(POLICY QTP0001)
  cmake_policy(SET QTP0001 NEW)
endif()

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Qml Quick)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Qml Quick)

qt_standard_project_setup()

add_executable(2gisTest
  main.cpp
  wordcounter.h
  wordcounter.cpp
  controller.h
  controller.cpp
  histogrammodel.h
  histogrammodel.cpp
)

qt_add_qml_module(2gisTest
    URI qmlFiles
    VERSION 1.0
    QML_FILES
    mainwindow.qml
)

target_link_libraries(2gisTest
    PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Qml
    Qt${QT_VERSION_MAJOR}::Quick
)

include(GNUInstallDirs)
install(TARGETS 2gisTest
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
