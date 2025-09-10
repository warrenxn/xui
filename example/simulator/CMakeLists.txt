cmake_minimum_required(VERSION 3.10)

project(gui)

set(CMAKE_GENERATOR "MinGW Makefiles")
set(CMAKE_C_COMPILER "C:/Program Files (x86)/mingw-w64/i686-8.1.0-win32-dwarf-rt_v6-rev0/mingw32/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "C:/Program Files (x86)/mingw-w64/i686-8.1.0-win32-dwarf-rt_v6-rev0/mingw32/bin/g++.exe")
set(CMAKE_MAKE_PROGRAM "C:/Program Files (x86)/mingw-w64/i686-8.1.0-win32-dwarf-rt_v6-rev0/mingw32/bin/make.exe")

set(SDL_DIR "C:/Program Files (x86)/mingw-w64/SDL2-2.32.6/i686-w64-mingw32")
set(SDL_LIB ${SDL_DIR}/lib)
set(SDL_BIN ${SDL_DIR}/bin)

set(CMAKE_CXX_STANDARD 11)

# Header search path.
include_directories(${SDL_DIR}/include/SDL2)
include_directories(${CMAKE_SOURCE_DIR}/inc)
include_directories(${CMAKE_SOURCE_DIR}/../demo)
include_directories(${CMAKE_SOURCE_DIR}/../../)

# Global marco
add_definitions(-DSDL_MAIN_HANDLED)


# Library search path.
link_directories(${SDL_LIB})

# Demo source files.

# SimpleGUI library source.
file(GLOB_RECURSE GUI_LIB_SRC_LIST "../../base/src/*.c" "../../widget/src/*.c")
# Static GUI library.
add_library(xui STATIC ${GUI_LIB_SRC_LIST})
# SimpleGUI demo source.
file(GLOB_RECURSE DEMO_EXAMPLE "../demo/*.c")

# Other application source
file(GLOB_RECURSE APP_SRC_LIST "src/*.cpp")

# Execution file target.
add_executable(gui ${APP_SRC_LIST} ${DEMO_EXAMPLE})

# Append linkage.
target_link_libraries(gui libSDL2.dll.a)
target_link_libraries(gui xui)


# Copy runtime needed.
file(COPY ${SDL_BIN}/SDL2.dll DESTINATION ${CMAKE_BINARY_DIR})
