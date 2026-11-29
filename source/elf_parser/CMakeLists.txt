add_library(elf_parser STATIC
    source/ElfParser.cpp
)

set_target_properties(elf_parser PROPERTIES FOLDER "source")

target_link_libraries(elf_parser PUBLIC common PRIVATE PkgConfig::LibElf)

target_include_directories(elf_parser
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
