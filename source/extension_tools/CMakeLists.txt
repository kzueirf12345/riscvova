add_library(extension_tools STATIC
    source/GInstruction.cpp
    source/TableDecoder.cpp
)

set_target_properties(extension_tools PROPERTIES FOLDER "source" POSITION_INDEPENDENT_CODE ON)
target_link_libraries(extension_tools PUBLIC isa gpu_guest_context)
target_include_directories(extension_tools PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
