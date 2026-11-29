find_package(PkgConfig REQUIRED)
pkg_check_modules(LibElf REQUIRED IMPORTED_TARGET libelf)

add_library(elf_loader STATIC
    source/ElfLoader.cpp
)

target_link_libraries(elf_loader PUBLIC common PRIVATE g_memory PkgConfig::LibElf)

set_target_properties(elf_loader PROPERTIES FOLDER "source")

target_include_directories(elf_loader
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
