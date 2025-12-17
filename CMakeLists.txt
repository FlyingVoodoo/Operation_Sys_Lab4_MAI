cmake_minimum_required(VERSION 3.10)
project(os_lab4_variant5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(contract1 SHARED
    sinintegral/sinintegral_rect.cpp
    calcE/calcE_pow.cpp
)
set_target_properties(contract1 PROPERTIES 
    OUTPUT_NAME "contract1" 
    PREFIX ""
    SUFFIX ".so"
)
target_include_directories(contract1 PUBLIC
    ${CMAKE_SOURCE_DIR}/sinintegral
    ${CMAKE_SOURCE_DIR}/calcE
)

add_library(contract2 SHARED
    sinintegral/sinintegral_trap.cpp
    calcE/calcE_series.cpp
)
set_target_properties(contract2 PROPERTIES 
    OUTPUT_NAME "contract2" 
    PREFIX ""
    SUFFIX ".so"
)
target_include_directories(contract2 PUBLIC
    ${CMAKE_SOURCE_DIR}/sinintegral
    ${CMAKE_SOURCE_DIR}/calcE
)

add_executable(program1 program1/main.cpp)
target_link_libraries(program1 PRIVATE contract1)
target_include_directories(program1 PRIVATE
    ${CMAKE_SOURCE_DIR}/sinintegral
    ${CMAKE_SOURCE_DIR}/calcE
)

add_executable(program2
    program2/main.cpp
    program2/DynamicLoader.cpp
)
target_link_libraries(program2 PRIVATE dl)
target_include_directories(program2 PRIVATE
    ${CMAKE_SOURCE_DIR}/sinintegral
    ${CMAKE_SOURCE_DIR}/calcE
)

add_custom_command(TARGET program2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:contract1>
        $<TARGET_FILE_DIR:program2>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:contract2>
        $<TARGET_FILE_DIR:program2>
)
