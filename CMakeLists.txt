cmake_minimum_required(VERSION 3.16)

project(devoir_4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(devoir_4
    main.cpp
    arbre.h
    arbre.cpp
    arbrebinaire.h
    arbrebinaire.cpp)

include(GNUInstallDirs)
install(TARGETS devoir_4
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
