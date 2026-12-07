add_library(gpu_guest_context STATIC source/GuestContext.cpp)
set_target_properties(gpu_guest_context PROPERTIES FOLDER "source" POSITION_INDEPENDENT_CODE ON)
target_link_libraries(gpu_guest_context PUBLIC common PRIVATE g_memory)
target_include_directories(gpu_guest_context PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_library(gpu STATIC
    source/GPU.cpp
    source/PrepareGuestStack.cpp
    source/system_calls/ISystemCall.cpp
    source/system_calls/SystemCallHandler.cpp
    source/system_calls/implementations/ExitSystemCall.cpp
    source/system_calls/implementations/ReadSystemCall.cpp
    source/system_calls/implementations/WriteSystemCall.cpp
)

set_target_properties(gpu PROPERTIES FOLDER "source")

target_link_libraries(gpu PUBLIC common isa PRIVATE g_memory gpu_guest_context)

target_include_directories(gpu
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
