#include "move_gen.h"
#include <bit>
#include <vector>

namespace Chess {

void generate_pawn_moves(const GameState &state, std::vector<Move> &moves,
                         const Color color) {
  // constant
  const int forward = color == Color::White ? 8 : -8;
  const int start_rank = color == Color::White ? 1 : 6;
  const uint64_t enemypiece = state.enemy_piece(color);
  const uint64_t occupied =
      state.enemy_piece(Color::White) | state.enemy_piece(Color::Black);

  uint64_t pawns =
      (color == Color::White) ? state.pos.WhitePawn : state.pos.BlackPawn;

  while (pawns) {
    int from = std::countr_zero(pawns);

    // Normal Move & Normal Promotion
    int one = from + forward;

    // checks if same piece occupied.
    if (!((1ULL << (one)) & occupied)) {

      // one push
      if ((1ULL << (one)) & LAST_RANKS) {
        for (const auto promo : {PieceType::Bishop, PieceType::Queen,
                                 PieceType::Knight, PieceType::Rook}) {
          moves.push_back(Move(from, one, MoveType::Promotion, promo));
        }
      } else {
        moves.push_back(Move(from, one));
      }
      // double push
      int two = one + forward;

      // from/8= row
      if (from / 8 == start_rank && !((1ULL << two) & occupied)) {
        moves.push_back(Move(from, two));
      }
    }

    // Capture & Promotion Capture
    auto attacks = pawnattack[static_cast<int>(color)][from] & enemypiece;
    while (attacks) {
      int to = std::countr_zero(attacks);
      if ((1ULL << to) & LAST_RANKS) {
        for (const auto promo : {PieceType::Bishop, PieceType::Queen,
                                 PieceType::Knight, PieceType::Rook}) {
          moves.push_back(Move(from, to, MoveType::Promotion, promo));
        }
      } else {
        moves.push_back(Move(from, to, MoveType::Capture));
      }
      attacks &= (attacks - 1);
    }

    pawns &= (pawns - 1);
  }
}

void generate_knight_moves(const GameState &state, std::vector<Move> &moves,
                           Color color) {
  const uint64_t enemypiece = state.enemy_piece(color);
  const uint64_t occupied =
      state.enemy_piece(Color::White) | state.enemy_piece(Color::Black);
  uint64_t knights =
      (color == Color::White) ? state.pos.WhiteKnight : state.pos.BlackKnight;

  while (knights) {
    int from = std::countr_zero(knights);
    uint64_t squares = knightattack[from];
    while (squares) {
      int to = std::countr_zero(squares);
      if ((1ULL << to) & enemypiece) {
        moves.push_back(Move(from, to, MoveType::Capture));
      } else if (!((1ULL << to) & occupied)) {
        moves.push_back(Move(from, to));
      }
      squares &= (squares - 1);
    }
    knights &= (knights - 1);
  }
}

void generate_king_moves(const GameState &state, std::vector<Move> &moves,
                         Color color) {
  const uint64_t enemypiece = state.enemy_piece(color);
  const uint64_t occupied =
      state.enemy_piece(Color::White) | state.enemy_piece(Color::Black);
  uint64_t king =
      (color == Color::White) ? state.pos.WhiteKing : state.pos.BlackKing;
  if (!king) {
    return;
  }
  int from = std::countr_zero(king);
  uint64_t squares = kingattack[from];
  while (squares) {
    int to = std::countr_zero(squares);
    if ((1ULL << to) & enemypiece) {
      moves.push_back(Move(from, to, MoveType::Capture));
    } else if (!((1ULL << to) & occupied)) {
      moves.push_back(Move(from, to));
    }
    squares &= (squares - 1);
  }
}

} // namespace Chess
