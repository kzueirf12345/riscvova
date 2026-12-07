cmake_minimum_required(VERSION 3.21)

project(riscvova LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # to generate compile_commands.json

set(CMAKE_BUILD_PARALLEL_LEVEL 1)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(
        -g
        -O0
        -fsanitize=address
        -fsanitize=undefined
        -fno-omit-frame-pointer
    )
    add_link_options(
        -fsanitize=address
        -fsanitize=undefined
    )
else()
    add_compile_options(-O2)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(LibElf REQUIRED IMPORTED_TARGET libelf)

add_subdirectory(source/common)
add_subdirectory(source/arg_parser)
add_subdirectory(source/g_memory)
add_subdirectory(source/isa)
add_subdirectory(source/extension_tools)
add_subdirectory(source/plugin_manager)
add_subdirectory(source/gpu)
add_subdirectory(source/elf_parser)
add_subdirectory(source/elf_loader)
add_subdirectory(isa/extensions)

add_executable(${CMAKE_PROJECT_NAME}
    source/main.cpp
)

target_link_libraries(${CMAKE_PROJECT_NAME} 
    PRIVATE 
        common 
        arg_parser 
        elf_loader
        gpu
        g_memory
        plugin_manager
)
