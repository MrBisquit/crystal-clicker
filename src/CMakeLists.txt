file(
    GLOB_RECURSE ${PROJECT_NAME}_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

message(STATUS "${${PROJECT_NAME}_SOURCES}")

# Create executable
if(WIN32 AND NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_executable(${PROJECT_NAME} WIN32 ${${PROJECT_NAME}_SOURCES})
else()
    add_executable(${PROJECT_NAME} ${${PROJECT_NAME}_SOURCES})
endif()

target_include_directories(
    ${PROJECT_NAME}
    PRIVATE
    ${INCLUDE_PATH}
)

target_link_libraries(
    ${PROJECT_NAME}
    raylib
)

# Assets
add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets/
    ${BINARY_DIR}
)