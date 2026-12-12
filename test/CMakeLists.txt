add_executable(test_translator
    test_main.cpp
    test_vector.cpp
    test_stack.cpp
    test_queue.cpp
    test_translator.cpp
)

target_link_libraries(test_translator PRIVATE translator gtest)
add_test(NAME translator_tests COMMAND test_translator)
