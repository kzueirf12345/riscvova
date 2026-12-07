add_library(plugin_manager STATIC
    source/PluginManager.cpp
    source/CompositeDecoder.cpp
)
target_include_directories(plugin_manager PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_link_libraries(plugin_manager PUBLIC isa PRIVATE ${CMAKE_DL_LIBS})
