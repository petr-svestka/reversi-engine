#include "MoveGenerator.h"
#include <array>
#include <cstdint>

namespace {
constexpr std::array<uint64_t, 8> ROW_MASKS = {
    0xFF00000000000000ULL, 0x00FF000000000000ULL, 0x0000FF0000000000ULL,
    0x000000FF00000000ULL, 0x00000000FF000000ULL, 0x0000000000FF0000ULL,
    0x000000000000FF00ULL, 0x00000000000000FFULL};
constexpr std::array<uint64_t, 8> COLUMN_MASKS = {
    0x8080808080808080ULL, 0x4040404040404040ULL, 0x2020202020202020ULL,
    0x1010101010101010ULL, 0x808080808080808ULL,  0x404040404040404ULL,
    0x202020202020202ULL,  0x101010101010101ULL};

constexpr uint64_t COLUMN_1_MASK = COLUMN_MASKS[0];
constexpr uint64_t COLUMN_12_MASK = COLUMN_1_MASK | COLUMN_MASKS[1];
constexpr uint64_t COLUMN_1234_MASK =
    COLUMN_12_MASK | COLUMN_MASKS[2] | COLUMN_MASKS[3];
constexpr uint64_t COLUMN_8_MASK = COLUMN_MASKS[7];
constexpr uint64_t COLUMN_78_MASK = COLUMN_MASKS[6] | COLUMN_8_MASK;

template <int Dir, int Step> uint64_t ShiftBitboard(uint64_t bitboard) {
  if constexpr (Dir == 1) {
    constexpr uint64_t mask = (Step == 1)   ? ~COLUMN_1_MASK
                              : (Step == 2) ? ~COLUMN_12_MASK
                                            : ~COLUMN_1234_MASK;
    return (bitboard & mask) << 1 * Step;
  } else if constexpr (Dir == 2) {
    constexpr uint64_t mask = (Step == 1)   ? ~COLUMN_8_MASK
                              : (Step == 2) ? ~COLUMN_78_MASK
                                            : COLUMN_1234_MASK;
    return (bitboard & mask) >> 1 * Step;
  } else if constexpr (Dir == 3)
    return bitboard << 8 * Step;
  else if constexpr (Dir == 4)
    return bitboard >> 8 * Step;
  else if constexpr (Dir == 5) {
    constexpr uint64_t mask = (Step == 1)   ? ~COLUMN_8_MASK
                              : (Step == 2) ? ~COLUMN_78_MASK
                                            : COLUMN_1234_MASK;
    return (bitboard & mask) << 7 * Step;
  } else if constexpr (Dir == 6) {
    constexpr uint64_t mask = (Step == 1)   ? ~COLUMN_1_MASK
                              : (Step == 2) ? ~COLUMN_12_MASK
                                            : ~COLUMN_1234_MASK;

    return (bitboard & mask) >> 7 * Step;
  } else if constexpr (Dir == 7) {
    constexpr uint64_t mask = (Step == 1)   ? ~COLUMN_1_MASK
                              : (Step == 2) ? ~COLUMN_12_MASK
                                            : ~COLUMN_1234_MASK;

    return (bitboard & mask) << 9 * Step;
  } else if constexpr (Dir == 8) {
    constexpr uint64_t mask = (Step == 1)   ? ~COLUMN_8_MASK
                              : (Step == 2) ? ~COLUMN_78_MASK
                                            : COLUMN_1234_MASK;

    return (bitboard & mask) >> 9 * Step;
  } else
    return bitboard;
}

template <int Dir>
uint64_t GenerateLegalMovesDir(uint64_t player, uint64_t enemy) {
  uint64_t legalMoves = 0;
  uint64_t emptySquares = ~(player | enemy);

  uint64_t iteration =
      ShiftBitboard<Dir, 1>(ShiftBitboard<Dir, 1>(player) & enemy);

  for (int i = 0; i < 6; i++) {
    legalMoves |= iteration & emptySquares;
    iteration = ShiftBitboard<Dir, 1>(iteration & enemy);
  }

  return legalMoves;
}

template <int Dir>
uint64_t GenerateEnemyMaskForMoveDir(uint64_t move, uint64_t player,
                                     uint64_t enemy) {
  uint64_t enemyMask = 0;
  uint64_t iteration = ShiftBitboard<Dir, 1>(move) & enemy;

  for (int i = 0; i < 7; i++) {
    enemyMask |= iteration;
    iteration = ShiftBitboard<Dir, 1>(iteration & enemy);
  }

  enemyMask *= ((enemyMask & player) != 0);
  enemyMask ^= enemyMask & player;

  return enemyMask;
}

} // namespace

uint64_t MoveGenerator::GenerateMoves(uint64_t player, uint64_t enemy) {

  uint64_t legalMoves = 0;

  legalMoves |= GenerateLegalMovesDir<1>(player, enemy) |
                GenerateLegalMovesDir<2>(player, enemy) |
                GenerateLegalMovesDir<3>(player, enemy) |
                GenerateLegalMovesDir<4>(player, enemy) |
                GenerateLegalMovesDir<5>(player, enemy) |
                GenerateLegalMovesDir<6>(player, enemy) |
                GenerateLegalMovesDir<7>(player, enemy) |
                GenerateLegalMovesDir<8>(player, enemy);

  return legalMoves;
}

uint64_t MoveGenerator::GenerateEnemyMaskForMove(uint64_t move, uint64_t player,
                                                 uint64_t enemy) {
  uint64_t enemyMask = 0;

  enemyMask |= GenerateEnemyMaskForMoveDir<1>(move, player, enemy) |
               GenerateEnemyMaskForMoveDir<2>(move, player, enemy) |
               GenerateEnemyMaskForMoveDir<3>(move, player, enemy) |
               GenerateEnemyMaskForMoveDir<4>(move, player, enemy) |
               GenerateEnemyMaskForMoveDir<5>(move, player, enemy) |
               GenerateEnemyMaskForMoveDir<6>(move, player, enemy) |
               GenerateEnemyMaskForMoveDir<7>(move, player, enemy) |
               GenerateEnemyMaskForMoveDir<8>(move, player, enemy);

  return enemyMask;
}
