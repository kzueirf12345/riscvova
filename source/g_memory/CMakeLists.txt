add_library(g_memory STATIC
    source/GMemory.cpp
    source/GPointer.cpp
    source/GRegisters.cpp
    source/GFloatRegisters.cpp
    source/GStack.cpp
)

set_target_properties(g_memory PROPERTIES FOLDER "source" POSITION_INDEPENDENT_CODE ON)

target_link_libraries(g_memory PUBLIC common)

target_include_directories(g_memory
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
