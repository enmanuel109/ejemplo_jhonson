cmake_minimum_required(VERSION 3.16)

project(ejemplo_johnson LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ejemplo_johnson main.cpp)

include(GNUInstallDirs)
install(TARGETS ejemplo_johnson
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
