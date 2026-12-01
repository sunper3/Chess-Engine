#pragma once
#include "board.h"
#include "lookuptable.h"
#include "types.h"
#include <vector>
namespace Chess {
std::vector<Move> GeneratePseudoLegalMoves(const GameState &state);
std::vector<Move> GenerateLegalMoves(const GameState &state);

// helpers
void generate_pawn_moves(const GameState &state, std::vector<Move> &moves,
                         Color color);
void generate_king_moves(const GameState &state, std::vector<Move> &moves,
                         Color color);
void generate_queen_moves(const GameState &state, std::vector<Move> &moves,
                          Color color);
void generate_knight_moves(const GameState &state, std::vector<Move> &moves,
                           Color color);

inline void generate_rook_moves(const GameState &state,
                                std::vector<Move> &moves, Color color);
inline void generate_bishop_moves(const GameState &state,
                                  std::vector<Move> &moves, Color color);

} // namespace Chess
