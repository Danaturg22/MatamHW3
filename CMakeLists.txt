
cmake_minimum_required(VERSION 3.29)
project(MatamHW3)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(MatamHW3
    main.cpp
    Person.cpp
    Person.h
    SortedList.h
    Task.cpp
    Task.h
    TaskManager.h
        TaskManager.cpp
        TaskManager.cpp)

