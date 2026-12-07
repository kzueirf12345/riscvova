foreach(extension IN ITEMS rv32i rv32m)
    add_library(${extension}_plugin MODULE
        ${extension}/decoder.cpp
        ${extension}/execution.cpp
    )
    target_link_libraries(${extension}_plugin PRIVATE extension_tools gpu_guest_context)
    set_target_properties(${extension}_plugin PROPERTIES
        PREFIX ""
        OUTPUT_NAME "${extension}"
        LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/plugins"
        CXX_VISIBILITY_PRESET hidden
    )
endforeach()

target_sources(rv32i_plugin PRIVATE
    rv32i/arithmetic.cpp
    rv32i/control_flow.cpp
    rv32i/memory.cpp
)
