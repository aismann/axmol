set(target_name LiveEditor)

FILE(GLOB_RECURSE LIVEEDITOR_SOURCES *.h;*.cpp;./**/*.h;./**/*.cpp)

add_library(${target_name} STATIC ${LIVEEDITOR_SOURCES})
target_include_directories(
    ${target_name} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_link_libraries(${target_name} box2d physics-nodes SDFGen)
ax_setup_ext_config(${target_name})
