### Eigen
set(EIGEN3_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/eigen-3.3.7 CACHE PATH "")


### GLEW
add_definitions(-DGLEW_STATIC)
add_library(glew glew-2.1.0/src/glew.c)

target_include_directories(glew PUBLIC glew-2.1.0/include)
set_target_properties(glew PROPERTIES FOLDER "Extern")
if(UNIX)
	target_link_libraries(glew "${CMAKE_DL_LIBS}")
endif(UNIX)

set(GLEW_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/glew-2.1.0/include CACHE INTERNAL "" FORCE)
set(GLEW_LIBRARIES glew CACHE INTERNAL "" FORCE)


### GLFW
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(glfw-3.3)
