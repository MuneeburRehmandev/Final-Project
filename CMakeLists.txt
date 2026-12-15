cmake_minimum_required(VERSION 3.28)
project(Final_Project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

if(WIN32)
    set(SFML_USE_STATIC_STD_LIBS ON CACHE BOOL "" FORCE)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM
)
FetchContent_MakeAvailable(SFML)

set(SOURCES
        main.cpp
        Module1.cpp
        Module2.cpp
        Module3.cpp
        Module4.cpp
        Module5.cpp
        Module6.cpp
)

if(WIN32)
    add_executable(Wordle WIN32 ${SOURCES})
    target_link_libraries(Wordle PRIVATE SFML::Graphics SFML::Main)
else()
    add_executable(Wordle ${SOURCES})
    target_link_libraries(Wordle PRIVATE SFML::Graphics)
endif()

if(MINGW)
    target_link_options(Wordle PRIVATE -static)
endif()

configure_file(words.txt words.txt COPYONLY)
configure_file(font.ttf font.ttf COPYONLY)
