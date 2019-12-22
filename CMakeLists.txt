cmake_minimum_required(VERSION 3.3)
project(SplineCollDet)

#set(CUDA_HOST_COMPILER /usr/bin/gcc-8)
#set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

set (CMAKE_CXX_STANDARD 11)
#Verbose Makefile Build
set(CMAKE_VERBOSE_MAKEFILE On)

#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -msse -msse2 -msse3")

# OpenGL
find_package(OpenGL REQUIRED)

# GLFW
find_package(glfw3 REQUIRED)
message(STATUS "Found GLFW3 in ${GLFW3_INCLUDE_DIR}")

# Eigen
find_package (Eigen3 3.3 REQUIRED NO_MODULE)

# Glew
find_package(GLEW REQUIRED)
find_package (Threads)

add_subdirectory(src)

add_subdirectory(apps)

#include_directories(${OPENGL_INCLUDE_DIR} 
#                    ${EIGEN3_INCLUDE_DIR} 
#                    ${GLEW_INCLUDE_DIRS}
#                    extern/igl/include/)
#
#set(LIBS ${OPENGL_LIBRARIES} ${GLEW_LIBRARIES} glfw ${GL3W_LIBRARY} Eigen3::Eigen Threads::Threads)
#
## Add your project files
#file(GLOB SRCFILES *.cpp)
#add_executable(${PROJECT_NAME}_bin ${SRCFILES})
#target_link_libraries(${PROJECT_NAME}_bin ${LIBS} )

