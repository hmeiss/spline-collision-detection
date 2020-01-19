file(GLOB SRCFILES *.cpp)
add_executable(Demo ${SRCFILES})
target_compile_features(Demo PRIVATE cxx_std_11)

set(LIBS ${OPENGL_LIBRARIES} ${GLEW_LIBRARIES} glfw Threads::Threads)
target_link_libraries(Demo PRIVATE SplineCollDet ${LIBS})

