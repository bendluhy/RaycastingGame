cmake_minimum_required(VERSION 3.10)

project(AsciiDoom LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include folder
include_directories(${PROJECT_SOURCE_DIR}/include)

# Collect all .cpp files from src/
file(GLOB SOURCES
    ${PROJECT_SOURCE_DIR}/src/*.cpp
)

# Executable
add_executable(${PROJECT_NAME} ${SOURCES})

# If you need pthreads on Windows MinGW:
if (MINGW)
    target_link_libraries(${PROJECT_NAME} )
endif()
