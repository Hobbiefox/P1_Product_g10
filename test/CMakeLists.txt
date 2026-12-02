add_executable(test_nodemap test_nodemap.c)
target_link_libraries(test_nodemap mtest nodemap)

discover_tests(test_nodemap)