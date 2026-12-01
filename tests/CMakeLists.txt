include(GoogleTest)

add_executable(tests
board_movegen_test.cpp
)

target_link_libraries(tests
    PRIVATE
    ChessEngine
    GTest::gtest_main
)

gtest_discover_tests(tests)
