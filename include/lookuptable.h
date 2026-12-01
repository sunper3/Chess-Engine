#include <cstdint>
inline uint64_t pawnattack[2][64]{};
inline uint64_t kingattack[64]{};
inline uint64_t knightattack[64]{};
constexpr uint64_t NOT_A_FILE = 0xFEFEFEFEFEFEFEFEULL;
constexpr uint64_t NOT_H_FILE = 0x7F7F7F7F7F7F7F7FULL;
constexpr uint64_t LAST_RANKS = 0xFF000000000000FFULL;
constexpr bool check_bound(int r, int c) {
  return r >= 0 && c >= 0 && r < 8 && c < 8;
}
inline void initPawnAttack() {
  for (uint64_t i = 8; i < 56; i++) {
    uint64_t square = (1ULL << i);
    // black
    pawnattack[1][i] =
        (((square & NOT_A_FILE) >> 9) | ((square & NOT_H_FILE) >> 7));
    // white
    pawnattack[0][i] =
        (((square & NOT_H_FILE) << 9) | ((square & NOT_A_FILE) << 7));
  }
}

inline void initKingAttack() {
  for (uint64_t i = 0; i < 64; ++i) {
    uint64_t square = 0ULL;
    int r = i / 8;
    int c = i % 8;
    if (check_bound(r + 1, c))
      square |= 1ULL << (i + 8);
    if (check_bound(r + 1, c + 1))
      square |= 1ULL << (i + 9);
    if (check_bound(r, c + 1))
      square |= 1ULL << (i + 1);
    if (check_bound(r - 1, c))
      square |= 1ULL << (i - 8);
    if (check_bound(r - 1, c - 1))
      square |= 1ULL << (i - 9);
    if (check_bound(r - 1, c + 1))
      square |= 1ULL << (i - 7);
    if (check_bound(r + 1, c - 1))
      square |= 1ULL << (i + 7);
    if (check_bound(r, c - 1))
      square |= 1ULL << (i - 1);
    kingattack[i] = square;
  }
}

inline void initKnightAttack() {
  for (uint64_t i = 0; i < 64; ++i) {
    uint64_t square = 0ULL;
    int r = i / 8;
    int c = i % 8;
    if (check_bound(r + 2, c + 1))
      square |= 1ULL << (i + 17);
    if (check_bound(r + 1, c + 2))
      square |= 1ULL << (i + 10);
    if (check_bound(r - 2, c + 1))
      square |= 1ULL << (i - 15);
    if (check_bound(r - 1, c + 2))
      square |= 1ULL << (i - 6);
    if (check_bound(r + 2, c - 1))
      square |= 1ULL << (i + 15);
    if (check_bound(r + 1, c - 2))
      square |= 1ULL << (i + 6);
    if (check_bound(r - 1, c - 2))
      square |= 1ULL << (i - 10);
    if (check_bound(r - 2, c - 1))
      square |= 1ULL << (i - 17);
    kingattack[i] = square;
  }
}
