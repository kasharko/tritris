add_executable(triangle_tests TriangleTests.cpp ../src/Triangle.cpp)
target_include_directories(triangle_tests PRIVATE ../include)
target_link_libraries(triangle_tests PRIVATE SFML::System)

add_test(NAME Triangle COMMAND triangle_tests)
