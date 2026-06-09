cmake_minimum_required(VERSION 3.20)

if(NOT DEFINED CMAKE_CXX_COMPILER)
  find_program(CLANGXX clang++)
  if(CLANGXX)
    set(CMAKE_CXX_COMPILER "${CLANGXX}" CACHE STRING "" FORCE)
  endif()
endif()

project(taytres LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fdiagnostics-color=always -fno-omit-frame-pointer")
set(CMAKE_CXX_FLAGS_DEBUG "-Og -g3 -DDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -march=native -flto")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "-O3 -march=native -flto")

find_package(PkgConfig REQUIRED)
pkg_check_modules(RAYLIB REQUIRED IMPORTED_TARGET raylib)

add_executable(taytres
  src/main.cpp
  src/board.cpp
  src/block.cpp
  src/game.cpp
  src/piece_bag.cpp
  src/renderer.cpp
  src/tetromino.cpp
)

target_include_directories(taytres PRIVATE
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/src
)

target_compile_options(taytres PRIVATE
  -Wall
  -Wextra
  -Wpedantic
  -Wshadow
  -Wformat=2
  -Wnull-dereference
  -Wdouble-promotion
  -Wimplicit-fallthrough
  -Wno-unused-parameter
)

target_link_libraries(taytres PRIVATE
  PkgConfig::RAYLIB
  m
  pthread
  dl
)

if(CMAKE_EXPORT_COMPILE_COMMANDS)
  file(CREATE_LINK
    "${CMAKE_BINARY_DIR}/compile_commands.json"
    "${CMAKE_SOURCE_DIR}/compile_commands.json"
    SYMBOLIC
  )
endif()
