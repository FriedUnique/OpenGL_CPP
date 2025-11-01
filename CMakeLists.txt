cmake_minimum_required(VERSION 3.10)
project(OpenGL_Gradinaru LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(OpenGL REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(GLEW CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

# Add executable
file(GLOB SOURCES
    src/*.cpp
    src/Utilities/Buffers/*.cpp
    src/Utilities/Mesh/*.cpp
    src/Utilities/Texture/*.cpp
    src/Utilities/*.cpp

)

add_executable(OpenGL_Gradinaru ${SOURCES} )

# Link libraries
target_link_libraries(OpenGL_Gradinaru PRIVATE OpenGL::GL glfw glm::glm GLEW::GLEW glad::glad ) # Added glad::glad


target_include_directories(OpenGL_Gradinaru PRIVATE
    ${CMAKE_SOURCE_DIR}/Resources
    ${CMAKE_SOURCE_DIR}/Resources/Shaders

    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/Utilities
    ${CMAKE_SOURCE_DIR}/src/Utilities/Buffers
    ${CMAKE_SOURCE_DIR}/src/Utilities/Mesh
    ${CMAKE_SOURCE_DIR}/src/Utilities/Texture
)

add_custom_command(TARGET OpenGL_Gradinaru POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/Resources" "$<TARGET_FILE_DIR:OpenGL_Gradinaru>/Resources"
    COMMENT "Copying Resources/ to build directory"
)