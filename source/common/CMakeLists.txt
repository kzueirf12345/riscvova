add_library(common STATIC
    source/Error.cpp
)

set_target_properties(common PROPERTIES FOLDER "source" POSITION_INDEPENDENT_CODE ON)

target_include_directories(common
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
