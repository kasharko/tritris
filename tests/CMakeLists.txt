add_executable(triangle_tests TriangleTests.cpp ../src/Triangle.cpp)
target_include_directories(triangle_tests PRIVATE ../include)

add_test(NAME Triangle COMMAND triangle_tests)
