foreach(extension IN ITEMS rv32i rv32m rv32zbb rv32f rv32zicsr)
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

target_sources(rv32f_plugin PRIVATE
    rv32f/FloatingPoint.cpp
    rv32f/arithmetic.cpp
    rv32f/comparison.cpp
    rv32f/conversion.cpp
)
target_compile_options(rv32f_plugin PRIVATE -frounding-math -ffp-contract=off)
