add_library(ChessEngine STATIC
    board.cc
    move_gen.cc
)

target_include_directories(ChessEngine
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(ChessEngine
    PRIVATE
    -Wall -Wextra -Wpedantic
)
