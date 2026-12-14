add_library(nodemap nodemap.c nodemap.h)

add_library(cost cost.c cost.h)

add_library(Dijkstra_pathfinding Dijkstra_pathfinding.c Dijkstra_pathfinding.h)

target_include_directories(nodemap PUBLIC .)

add_executable(main main.c)

target_link_libraries(main nodemap cost Dijkstra_pathfinding m)



