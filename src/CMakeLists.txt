cmake_minimum_required(VERSION 3.16)

project(GDDASGO_MC02 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
    main.cpp
    room.cpp
    matrix.cpp
    bfsearch.cpp
    dfsearch.cpp
    djk.cpp
)

# Headers are listed so they show up in the Visual Studio Solution Explorer
set(HEADERS
    pch.h
    room.h
    matrix.h
    search.h
    djk.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})