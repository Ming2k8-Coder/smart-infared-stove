cmake_minimum_required(VERSION 3.16)
project(SmartInfraredStove C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4 /WX-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wstrict-prototypes -Wshadow)
endif()

option(BUILD_TESTS "Build stove application unit tests" ON)

# Reuse hardware-agnostic DC-neutral TRIAC core from submodule
add_subdirectory(third_party/efficient-triac-drive EXCLUDE_FROM_ALL)

add_library(stove_app STATIC
    app/src/stove_safety.c
    app/src/stove_pid.c
    app/src/stove_controller.c
)

target_include_directories(stove_app PUBLIC
    app/inc
    third_party/efficient-triac-drive/core/inc
)

target_link_libraries(stove_app PUBLIC triac_core)

if(BUILD_TESTS)
    enable_testing()

    add_executable(test_stove_controller
        tests/test_stove_controller.c
    )
    target_link_libraries(test_stove_controller PRIVATE stove_app)
    add_test(NAME TestStoveController COMMAND test_stove_controller)
endif()
