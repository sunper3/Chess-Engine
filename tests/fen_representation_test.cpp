#include "board.h"
#include <cstdint>
#include <gtest/gtest.h>

TEST(FEN_TEST, DefaultFen) {
  std::string fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
  Chess::GameState state;
  state.get_fen(fen);
  uint64_t whitepawn = 0x000000000000FF00ULL;
  uint64_t blackpawn = 0x00FF000000000000ULL;
  uint64_t whiteRook = 0x0000000000000081ULL;
  uint64_t blackRook = 0x8100000000000000ULL;
  uint64_t whiteKnight = 0x0000000000000042ULL;
  uint64_t blackKnight = 0x4200000000000000ULL;
  uint64_t whiteBishop = 0x0000000000000024ULL;
  uint64_t blackBishop = 0x2400000000000000ULL;
  uint64_t whiteQueen = 0x0000000000000008ULL;
  uint64_t blackQueen = 0x0800000000000000ULL;
  uint64_t whiteKing = 0x0000000000000010ULL;
  uint64_t blackKing = 0x1000000000000000ULL;

  EXPECT_EQ(state.pos.BlackKing, blackKing) << "1";
  EXPECT_EQ(state.pos.BlackKnight, blackKnight) << "2";
  EXPECT_EQ(state.pos.BlackBishop, blackBishop) << "3";
  EXPECT_EQ(state.pos.BlackQueen, blackQueen) << "4";
  EXPECT_EQ(state.pos.BlackPawn, blackpawn) << "5";
  EXPECT_EQ(state.pos.BlackRook, blackRook) << "6";
  EXPECT_EQ(state.pos.BlackKing, blackKing) << "7";

  EXPECT_EQ(state.pos.WhiteKing, whiteKing) << "8";
  EXPECT_EQ(state.pos.WhiteKnight, whiteKnight) << "9";
  EXPECT_EQ(state.pos.WhiteBishop, whiteBishop) << "10";
  EXPECT_EQ(state.pos.WhiteQueen, whiteQueen) << "11";
  EXPECT_EQ(state.pos.WhitePawn, whitepawn) << "12";
  EXPECT_EQ(state.pos.WhiteRook, whiteRook) << "13";
  EXPECT_EQ(state.pos.WhiteKing, whiteKing) << "14";
}
/*




 */
