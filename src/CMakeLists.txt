add_library(nodemap nodemap.c
        nodemap.h)

add_library(expected_cost expected_cost.c expected_cost.h)

target_include_directories(nodemap PUBLIC .)

add_executable(main main.c
        Djikstra_pathfinding.c)

target_link_libraries(main nodemap expected_cost m)



