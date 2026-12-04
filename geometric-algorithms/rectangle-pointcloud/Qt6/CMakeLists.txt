cmake_minimum_required(VERSION 3.16)

project(qt_console_app LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Test Gui)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Test Gui)

add_executable(qt_console_app
  main.cpp
  max_area_rectangle.h
)
add_executable(qt_unit_tests
  testmaxarea.cpp
)
target_link_libraries(qt_console_app PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(qt_unit_tests PRIVATE Qt${QT_VERSION_MAJOR}::Test)

include(GNUInstallDirs)
install(TARGETS qt_console_app
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
