add_library(isa INTERFACE)

set_target_properties(isa PROPERTIES FOLDER "source")
target_link_libraries(isa INTERFACE common)
target_include_directories(isa INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
