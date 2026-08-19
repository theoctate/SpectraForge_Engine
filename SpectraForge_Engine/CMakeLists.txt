cmake_minimum_required(VERSION 3.15)

# 1. Point to vcpkg BEFORE the project starts
set(CMAKE_TOOLCHAIN_FILE "E:/coding/application/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")

project(SpectraForge_Engine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2. Find the "Engine Parts"
find_package(glfw3 CONFIG REQUIRED)
find_package(GLEW REQUIRED)
find_package(imgui CONFIG REQUIRED)

# 3. Tell CMake which files to turn into an .exe
add_executable(SpectraForge 
    main.cpp 
    # If you create more .cpp files, list them here
)

# 4. Connect the libraries to your program
target_link_libraries(SpectraForge PRIVATE 
    glfw 
    GLEW::GLEW 
    imgui::imgui
    opengl32
)