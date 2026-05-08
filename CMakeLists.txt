cmake_minimum_required(VERSION 3.16)

project(task)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

add_executable(task
    main.cpp
    MainWindow.cpp
    MainWindow.h
    AddTaskDialog.cpp
    AddTaskDialog.h
    TaskItem.cpp
    TaskItem.h
)

target_link_libraries(task PRIVATE Qt6::Widgets)
