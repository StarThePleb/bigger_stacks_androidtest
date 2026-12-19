cmake_minimum_required(VERSION 3.20)
project(bigger_stacks-1.0.1.pkmod C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(ANDROID)
    set(MT_PLATFORM "android-arm64")
elseif(WIN32)
    set(MT_PLATFORM "windows-x64")
elseif(APPLE)
    set(MT_PLATFORM "macos-arm64")
else()
    set(MT_PLATFORM "linux-x64")
endif()

add_library(mod SHARED src/mod.c)
target_include_directories(mod PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
set_target_properties(mod PROPERTIES
    PREFIX ""
    OUTPUT_NAME "mod"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/stage/bin/${MT_PLATFORM}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/stage/bin/${MT_PLATFORM}"
)

configure_file("${CMAKE_CURRENT_SOURCE_DIR}/mod.toml" "${CMAKE_BINARY_DIR}/stage/mod.toml" COPYONLY)

add_custom_target(package_mod
    DEPENDS mod
    COMMAND ${CMAKE_COMMAND} -E tar "cfv" "${CMAKE_BINARY_DIR}/bigger_stacks-1.0.1.pkmod" --format=zip .
    COMMAND ${CMAKE_COMMAND} -E sha256sum "${CMAKE_BINARY_DIR}/bigger_stacks-1.0.1.pkmod"
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/stage"
    COMMENT "Packing bigger_stacks-1.0.1.pkmod and computing SHA-256"
)
