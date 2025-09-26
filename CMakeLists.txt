cmake_minimum_required(VERSION 3.21)

project(StrategyGame)

file(GLOB SOURCES 
    "src/*.cpp" 
    "${IMGUI_SOURCE_DIR}/imgui.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_draw.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_widgets.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_tables.cpp"
    "${IMGUI_SOURCE_DIR}/imgui_demo.cpp"
    "${IMGUI_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
    "${IMGUI_SOURCE_DIR}/backends/imgui_impl_glfw.cpp"
    "${GLAD_SOURCE_DIR}/glad.c"
)

add_executable(StrategyGame ${SOURCES})

target_include_directories(StrategyGame PRIVATE 
    ${GLAD_INCLUDE_DIR} 
    ${GLFW_INCLUDE_DIR} 
    ${IMGUI_SOURCE_DIR} 
    "${IMGUI_SOURCE_DIR}/backends"
    ${STBIMAGE_SOURCE_DIR}
)

message(${GLAD_INCLUDE_DIR})

find_library(GLFW_LIB "${GLFW_LIBRARY_DIR}/glfw3.lib")
find_package(OpenGL REQUIRED)

target_link_libraries(StrategyGame PRIVATE ${GLFW_LIB}) #${OPENGL_gl_LIBRARY})

add_custom_command(TARGET StrategyGame POST_BUILD 
        COMMAND ${CMAKE_COMMAND} -E copy_if_different 
        "${CMAKE_SOURCE_DIR}/res/tiles.png"
        $<TARGET_FILE_DIR:StrategyGame>
)