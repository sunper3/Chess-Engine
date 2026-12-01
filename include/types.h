#pragma once
#include <cstdint>

namespace Chess {
struct Position {

  uint64_t WhitePawn{};
  uint64_t WhiteKnight{};
  uint64_t WhiteQueen{};
  uint64_t WhiteKing{};
  uint64_t WhiteRook{};
  uint64_t WhiteBishop{};

  uint64_t BlackPawn{};
  uint64_t BlackKnight{};
  uint64_t BlackQueen{};
  uint64_t BlackKing{};
  uint64_t BlackRook{};
  uint64_t BlackBishop{};
};
enum class Color { White = 0, Black = 1 };
enum class PieceType { None, Pawn, Knight, Bishop, Rook, Queen, King };

enum class MoveType : uint8_t {
  Normal,
  Capture,
  PromotionCapture,
  Enpassant,
  KingSideCastle,
  QueenSideCastle,
  Promotion
};

struct Move {
  Move(int from, int to, MoveType type = MoveType::Normal,
       PieceType PromotionPiece = PieceType::None)
      : from{from}, to{to}, type{type}, PromotionPiece{PromotionPiece} {}
  int from;
  int to;
  MoveType type = MoveType::Normal;
  PieceType PromotionPiece = PieceType::None;
};

struct Piece {
  PieceType type;
  Color color;
};

} // namespace Chess
