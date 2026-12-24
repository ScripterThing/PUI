cmake_minimum_required(VERSION 4.5.1)

project(PUI LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/glfw)
add_subdirectory(external/glm)

file(GLOB_RECURSE SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)

add_executable(PUI
    ${SOURCES}

    external/glad/src/gl.c
)

target_include_directories(PUI PRIVATE
    include
    external/stb
    external/glad/include
)

target_link_libraries(PUI PRIVATE 
    glfw
    glm::glm
)

find_package(OpenGL REQUIRED)
find_package(Freetype REQUIRED)

target_link_libraries(PUI PRIVATE
    OpenGL::GL
    Freetype::Freetype
)

add_custom_command(TARGET PUI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/resources"
    "$<TARGET_FILE_DIR:PUI>/resources"
)