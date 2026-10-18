add_executable(test_canvas test_canvas.cpp)
target_link_libraries(test_canvas PRIVATE libgolden)
target_compile_options(test_canvas PRIVATE -Wall -Wextra)
add_test(NAME test_canvas COMMAND test_canvas)

add_executable(test_undo test_undo.cpp)
target_link_libraries(test_undo PRIVATE libgolden)
target_compile_options(test_undo PRIVATE -Wall -Wextra)
add_test(NAME test_undo COMMAND test_undo)
