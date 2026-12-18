cmake_minimum_required(VERSION 3.10)
project(Lab2_ProducerConsumer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab2 main.cpp)

add_custom_command(TARGET lab2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_SOURCE_DIR}/contacts.txt
            $<TARGET_FILE_DIR:lab2>/contacts.txt)

set_target_properties(lab2 PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:lab2>")