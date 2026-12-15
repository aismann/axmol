set(target_name DrawNodeEx)

FILE(GLOB_RECURSE DrawNodeEx_SOURCES ./*.h;./*.cpp)

add_library(${target_name} ${DrawNodeEx_SOURCES})

target_link_libraries(${target_name} poly2tri clipper2)

target_include_directories(${target_name} PUBLIC src)
ax_setup_ext_config(${target_name})
