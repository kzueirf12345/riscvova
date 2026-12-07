add_library(isa STATIC
    source/plugin/GDecodedInstruction.cpp
)

set_target_properties(isa PROPERTIES FOLDER "source" POSITION_INDEPENDENT_CODE ON)
target_link_libraries(isa PUBLIC common)
target_include_directories(isa PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

if(CMAKE_EXPORT_COMPILE_COMMANDS AND CMAKE_GENERATOR MATCHES "Ninja|Makefiles")
    # Give clangd the ISA flags when it opens a header as a translation unit.
    file(GLOB isa_headers CONFIGURE_DEPENDS
        include/isa/*.hpp include/isa/plugin/*.hpp
    )
    set_source_files_properties(${isa_headers} PROPERTIES LANGUAGE CXX)
    add_library(isa_header_commands OBJECT EXCLUDE_FROM_ALL ${isa_headers})
    target_link_libraries(isa_header_commands PRIVATE isa)
endif()
