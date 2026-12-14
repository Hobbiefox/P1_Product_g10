add_library(nodemap nodemap.c
        nodemap.h)

add_library(expected_cost expected_cost.c expected_cost.h)

add_library(dijkstra_pathfinding dijkstra_pathfinding.c dijkstra_pathfinding.h)

target_include_directories(nodemap PUBLIC .)

add_executable(main main.c)

target_link_libraries(main nodemap expected_cost dijkstra_pathfinding m)



