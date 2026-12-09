add_library(nodemap nodemap.c
        nodemap.h)
target_include_directories(nodemap PUBLIC .)

add_executable(main main.c
        Djikstra_pathfinding.c)
target_link_libraries(main nodemap)