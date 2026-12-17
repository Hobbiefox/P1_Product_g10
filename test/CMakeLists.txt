add_executable(test_nodemap test_nodemap.c)

target_link_libraries(test_nodemap mtest Dijkstra_pathfinding nodemap cost m)

discover_tests(test_nodemap)