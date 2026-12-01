#include "types.h"
#include <string_view>

namespace Chess {
class GameState {

public:
  void get_fen(std::string_view fen);
  std::pair<bool, bool> castling_rights(Color color) const;
  std::pair<int, int> enpassant_square() const;
  uint64_t enemy_piece(Color curr) const;
  bool whiteToPlay;
  Position pos;

private:
  int half_move_clock;
  int full_move_clock;
  int enpassant_row;
  int enpassant_col;
  bool white_queen_side;
  bool black_queen_side;
  bool white_king_side;
  bool black_king_side;
};

} // namespace Chess
