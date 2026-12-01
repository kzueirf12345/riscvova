add_library(gpu STATIC
    source/GPU.cpp
)

set_target_properties(gpu PROPERTIES FOLDER "source")

target_link_libraries(gpu PUBLIC common PRIVATE g_memory)

target_include_directories(gpu
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
