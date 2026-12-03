file(GLOB_RECURSE app_sources
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/components/*.cpp"
    "${CMAKE_SOURCE_DIR}/tests/*.cpp"
)

idf_component_register(
    SRCS ${app_sources}
    INCLUDE_DIRS "../include"
)