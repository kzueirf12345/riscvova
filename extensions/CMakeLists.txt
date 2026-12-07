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
