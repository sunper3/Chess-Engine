#include "move_gen.h"
#include <bit>
#include <cstdint>
#include <gtest/gtest.h>
#include <utility>
#include <vector>

using namespace Chess;

namespace {

// Change these three if your Move uses different names (e.g. m.from())
int from_of(const Move &m) { return m.from; }
int to_of(const Move &m) { return m.to; }
MoveType type_of(const Move &m) { return m.type; }

constexpr const char *START =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

GameState load(const char *fen) {
  GameState state;
  state.get_fen(fen);
  return state;
}

std::vector<Move> pawn_moves(const char *fen, Color color) {
  std::vector<Move> moves;
  generate_pawn_moves(load(fen), moves, color);
  return moves;
}

std::vector<Move> king_moves(const char *fen, Color color) {
  std::vector<Move> moves;
  generate_king_moves(load(fen), moves, color);
  return moves;
}

// number of moves going from -> to
int count(const std::vector<Move> &moves, int from, int to) {
  int n = 0;
  for (const auto &m : moves)
    n += (from_of(m) == from && to_of(m) == to);
  return n;
}

bool is_capture(const std::vector<Move> &moves, int from, int to) {
  for (const auto &m : moves)
    if (from_of(m) == from && to_of(m) == to)
      return type_of(m) == MoveType::Capture;
  return false;
}

uint64_t bit(int square) { return 1ULL << square; }

class MoveGenTest : public ::testing::Test {
protected:
  static void SetUpTestSuite() {
    initPawnAttack();
    initKingAttack();
  }
};
using PawnTest = MoveGenTest;
using KingTest = MoveGenTest;

} // namespace

// 1
TEST(BoardTest, StartPositionHas32PiecesWithoutOverlap) {
  const auto s = load(START);
  const auto &p = s.pos;
  const uint64_t boards[] = {p.WhitePawn, p.WhiteKnight, p.WhiteBishop,
                             p.WhiteRook, p.WhiteQueen,  p.WhiteKing,
                             p.BlackPawn, p.BlackKnight, p.BlackBishop,
                             p.BlackRook, p.BlackQueen,  p.BlackKing};

  uint64_t all = 0;
  for (uint64_t b : boards) {
    EXPECT_EQ(all & b, 0ULL) << "two pieces share a square";
    all |= b;
  }
  EXPECT_EQ(all, 0xFFFF00000000FFFFULL);
  EXPECT_EQ(std::popcount(all), 32);
}
// 2
TEST(BoardTest, EnemyPieceReturnsTheOtherSide) {
  const auto s = load(START);
  EXPECT_EQ(s.enemy_piece(Color::White), 0xFFFF000000000000ULL);
  EXPECT_EQ(s.enemy_piece(Color::Black), 0x000000000000FFFFULL);
}
// 3
TEST(BoardTest, CornersMapToCorrectBits) {
  const auto s = load("r6r/8/8/8/8/8/8/R6R w - - 0 1");
  EXPECT_EQ(s.pos.WhiteRook, bit(0) | bit(7));
  EXPECT_EQ(s.pos.BlackRook, bit(56) | bit(63));
}
// 4
TEST(BoardTest, SideToMoveAndEnPassant) {
  const auto s =
      load("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1");
  EXPECT_FALSE(s.whiteToPlay);
  EXPECT_EQ(s.enpassant_square(), std::make_pair(2, 4)); // row, col
  EXPECT_NE(s.pos.WhitePawn & bit(28), 0ULL);            // e4 filled
  EXPECT_EQ(s.pos.WhitePawn & bit(12), 0ULL);            // e2 empty
}
// 5
TEST(BoardTest, PartialCastlingRights) {
  const auto s = load("r3k2r/8/8/8/8/8/8/R3K2R w Kq - 0 1");
  EXPECT_EQ(s.castling_rights(Color::White), std::make_pair(true, false));
  EXPECT_EQ(s.castling_rights(Color::Black), std::make_pair(false, true));
}
// 6
TEST(BoardTest, ReloadingClearsOldState) {
  auto s = load(START);
  s.get_fen("8/8/8/8/P6p/8/8/8 b - - 0 1");
  EXPECT_EQ(s.pos.WhitePawn, bit(24));
  EXPECT_EQ(s.pos.BlackPawn, bit(31));
  EXPECT_EQ(s.pos.WhiteKing, 0ULL);
  EXPECT_EQ(s.pos.BlackRook, 0ULL);
  EXPECT_FALSE(s.whiteToPlay);
  EXPECT_EQ(s.castling_rights(Color::White), std::make_pair(false, false));
  EXPECT_EQ(s.enpassant_square(), std::make_pair(-1, -1));
}

// ---------------- Pawn moves ----------------
// 7
TEST_F(PawnTest, StartPositionHas16MovesPerSide) {
  const auto white = pawn_moves(START, Color::White);
  EXPECT_EQ(white.size(), 16u);
  EXPECT_EQ(count(white, 8, 16), 1); // a2-a3
  EXPECT_EQ(count(white, 8, 24), 1); // a2-a4

  const auto black = pawn_moves(START, Color::Black);
  EXPECT_EQ(black.size(), 16u);
  EXPECT_EQ(count(black, 48, 40), 1); // a7-a6
  EXPECT_EQ(count(black, 48, 32), 1); // a7-a5
}
// 8
TEST_F(PawnTest, NoDoublePushOffStartingRank) {
  const auto m = pawn_moves("8/8/8/8/8/4P3/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 1u) << m.size();
  EXPECT_EQ(count(m, 20, 28), 1);
}
// 9
TEST_F(PawnTest, OwnPieceAheadBlocksBothPushes) {
  EXPECT_TRUE(
      pawn_moves("8/8/8/8/8/4N3/4P3/8 w - - 0 1", Color::White).empty());
}
// 10
TEST_F(PawnTest, EnemyPieceAheadCannotBeCaptured) {
  EXPECT_TRUE(
      pawn_moves("8/8/8/8/8/4n3/4P3/8 w - - 0 1", Color::White).empty());
}

TEST_F(PawnTest, PieceTwoAheadAllowsOnlySinglePush) {
  const auto m = pawn_moves("8/8/8/8/4n3/8/4P3/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 1u);
  EXPECT_EQ(count(m, 12, 20), 1);
}

TEST_F(PawnTest, WhiteCapturesBothDiagonals) {
  const auto m = pawn_moves("8/8/8/3p1p2/4P3/8/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 3u);
  EXPECT_TRUE(is_capture(m, 28, 35));
  EXPECT_TRUE(is_capture(m, 28, 37));
}

TEST_F(PawnTest, BlackCapturesBothDiagonals) {
  const auto m = pawn_moves("8/8/8/4p3/3P1P2/8/8/8 b - - 0 1", Color::Black);
  EXPECT_EQ(m.size(), 3u);
  EXPECT_TRUE(is_capture(m, 36, 27));
  EXPECT_TRUE(is_capture(m, 36, 29));
}

TEST_F(PawnTest, CannotCaptureOwnPieces) {
  const auto m = pawn_moves("8/8/8/3P1P2/4P3/8/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 3u); // one push each
  EXPECT_EQ(count(m, 28, 35), 0);
  EXPECT_EQ(count(m, 28, 37), 0);
}

TEST_F(PawnTest, NoWrapFromAFile) {
  const auto m = pawn_moves("8/8/8/8/P6p/8/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 1u);
  EXPECT_EQ(count(m, 24, 31), 0);
}

TEST_F(PawnTest, NoWrapFromHFile) {
  const auto m = pawn_moves("8/8/p7/8/7P/8/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 1u);
  EXPECT_EQ(count(m, 31, 40), 0);
}

TEST_F(PawnTest, NoWrapForBlack) {
  const auto m = pawn_moves("8/8/8/p7/8/7P/8/8 b - - 0 1", Color::Black);
  EXPECT_EQ(m.size(), 1u);
  EXPECT_EQ(count(m, 32, 23), 0);
}

TEST_F(PawnTest, WhiteQuietPromotionGivesFourMoves) {
  const auto m = pawn_moves("8/P7/8/8/8/8/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 4u);
  EXPECT_EQ(count(m, 48, 56), 4);
}

TEST_F(PawnTest, BlackQuietPromotionGivesFourMoves) {
  const auto m = pawn_moves("8/8/8/8/8/8/7p/8 b - - 0 1", Color::Black);
  EXPECT_EQ(m.size(), 4u);
  EXPECT_EQ(count(m, 15, 7), 4);
}

TEST_F(PawnTest, BlockedPromotionGivesNoMoves) {
  EXPECT_TRUE(pawn_moves("n7/P7/8/8/8/8/8/8 w - - 0 1", Color::White).empty());
}

TEST_F(PawnTest, PromotionCaptureTargetsCapturedSquare) {
  const auto m = pawn_moves("1n6/P7/8/8/8/8/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 8u);
  EXPECT_EQ(count(m, 48, 56), 4); // straight
  EXPECT_EQ(count(m, 48, 57), 4); // capture on b8
}

// ---------------- King moves ----------------

TEST_F(KingTest, CornerA1HasThreeMoves) {
  const auto m = king_moves("8/8/8/8/8/8/8/K7 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 3u);
  EXPECT_EQ(count(m, 0, 1), 1);
  EXPECT_EQ(count(m, 0, 8), 1);
  EXPECT_EQ(count(m, 0, 9), 1);
}

TEST_F(KingTest, CornerH8HasThreeMoves) {
  const auto m = king_moves("7k/8/8/8/8/8/8/8 b - - 0 1", Color::Black);
  EXPECT_EQ(m.size(), 3u);
  EXPECT_EQ(count(m, 63, 54), 1);
  EXPECT_EQ(count(m, 63, 55), 1);
  EXPECT_EQ(count(m, 63, 62), 1);
}

TEST_F(KingTest, CentreHasEightMoves) {
  const auto m = king_moves("8/8/8/8/3K4/8/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 8u);
}

TEST_F(KingTest, EdgeHasFiveMovesWithoutWrapping) {
  const auto m = king_moves("8/8/8/8/7K/8/8/8 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 5u);
  EXPECT_EQ(count(m, 31, 32), 0); // a5
}

TEST_F(KingTest, StartPositionHasNoMoves) {
  EXPECT_TRUE(king_moves(START, Color::White).empty());
  EXPECT_TRUE(king_moves(START, Color::Black).empty());
}

TEST_F(KingTest, CapturesEnemyButNotOwnPiece) {
  const auto m = king_moves("8/8/8/8/8/8/rP6/K7 w - - 0 1", Color::White);
  EXPECT_EQ(m.size(), 2u);
  EXPECT_TRUE(is_capture(m, 0, 8)); // black rook on a2
  EXPECT_EQ(count(m, 0, 9), 0);     // own pawn on b2
  EXPECT_EQ(count(m, 0, 1), 1);     // empty b1
}

TEST_F(KingTest, MissingKingGeneratesNothing) {
  EXPECT_TRUE(king_moves("8/8/8/8/8/8/8/8 w - - 0 1", Color::White).empty());
}
