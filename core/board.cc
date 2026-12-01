#include "board.h"
#include "types.h"
#include <charconv>
#include <cstdint>
#include <string_view>
#include <utility>
namespace Chess {
namespace {
constexpr int to_square(int row, int col) { return row * 8 + col; }

} // namespace

void GameState::get_fen(std::string_view fen) {
  // clear state
  pos.WhitePawn = pos.WhiteKnight = pos.WhiteBishop = 0;
  pos.WhiteRook = pos.WhiteQueen = pos.WhiteKing = 0;
  pos.BlackPawn = pos.BlackKnight = pos.BlackBishop = 0;
  pos.BlackRook = pos.BlackQueen = pos.BlackKing = 0;
  white_king_side = white_queen_side = false;
  black_king_side = black_queen_side = false;
  enpassant_col = -1;
  enpassant_row = -1;
  half_move_clock = 0;
  full_move_clock = 1;

  auto next_field = [&fen]() {
    size_t space = fen.find(' ');
    std::string_view field = fen.substr(0, space);
    fen.remove_prefix(space == std::string_view::npos ? fen.size() : space + 1);
    return field;
  };

  std::string_view board = next_field();
  int row = 0;
  int col = 0;
  for (const auto &c : board) {
    if (c == '/') {
      row++;
      col = 0;
      continue;
    }
    switch (c) {
    case 'r':
      pos.BlackRook |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'b':
      pos.BlackBishop |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'k':
      pos.BlackKing |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'q':
      pos.BlackQueen |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'p':
      pos.BlackPawn |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'n':
      pos.BlackKnight |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'R':
      pos.WhiteRook |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'B':
      pos.WhiteBishop |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'K':
      pos.WhiteKing |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'Q':
      pos.WhiteQueen |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'P':
      pos.WhitePawn |= (1ULL << (to_square(7 - row, col)));
      break;
    case 'N':
      pos.WhiteKnight |= (1ULL << (to_square(7 - row, col)));
      break;
    default:
      col += c - '1';

      break;
    }
    col++;
  }

  std::string_view turn = next_field();
  whiteToPlay = (turn == "w");

  std::string_view casting_rights = next_field();
  for (const auto &c : casting_rights) {
    switch (c) {
    case 'K':
      white_king_side = true;
      break;
    case 'k':
      black_king_side = true;
      break;
    case 'q':
      black_queen_side = true;
      break;
    case 'Q':
      white_queen_side = true;
      break;
    default:
      break;
    }
  }
  std::string_view enpassantTarget = next_field();
  if (enpassantTarget.size() > 1) {
    enpassant_col = enpassantTarget[0] - 'a';
    enpassant_row = enpassantTarget[1] - '1';
  }
  std::string_view half_move = next_field();
  std::from_chars(half_move.data(), half_move.data() + half_move.size(),
                  half_move_clock);

  std::string_view full = next_field();
  std::from_chars(full.data(), full.data() + full.size(), full_move_clock);
}
std::pair<bool, bool> GameState::castling_rights(Color color) const {
  return (color == Color::White)
             ? std::make_pair(white_king_side, white_queen_side)
             : std::make_pair(black_king_side, black_queen_side);
}

std::pair<int, int> GameState::enpassant_square() const {
  return std::make_pair(enpassant_row, enpassant_col);
}
uint64_t GameState::enemy_piece(Color curr) const {
  return (curr == Color::Black)
             ? pos.WhiteKnight | pos.WhiteKing | pos.WhiteQueen |
                   pos.WhiteBishop | pos.WhitePawn | pos.WhiteRook
             : pos.BlackBishop | pos.BlackPawn | pos.BlackQueen |
                   pos.BlackKnight | pos.BlackRook | pos.BlackKing;
}

} // namespace Chess
