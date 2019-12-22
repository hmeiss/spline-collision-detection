file(GLOB HEADER_LIST CONFIGURE_DEPENDS "${SplineCollDet_SOURCE_DIR}/include/*.h")
file(GLOB SOURCE_LIST CONFIGURE_DEPENDS "${SplineCollDet_SOURCE_DIR}/src/*.cpp")

add_library(SplineCollDet ${SOURCE_LIST} ${HEADER_LIST})

target_include_directories(SplineCollDet PUBLIC ../include)
target_include_directories(SplineCollDet PUBLIC ${EIGEN3_INCLUDE_DIR})

target_compile_features(SplineCollDet PUBLIC cxx_std_11)

