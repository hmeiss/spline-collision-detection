file(GLOB SRCFILES *.cpp)
add_executable(Demo ${SRCFILES})
target_compile_features(Demo PRIVATE cxx_std_11)

set(LIBS ${OPENGL_LIBRARIES} ${GLEW_LIBRARIES} glfw ${GL3W_LIBRARY} Eigen3::Eigen Threads::Threads)
target_link_libraries(Demo PRIVATE SplineCollDet ${LIBS})

