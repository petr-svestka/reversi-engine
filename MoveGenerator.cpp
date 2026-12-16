#include "MoveGenerator.h"
#include <array>
#include <bit>
#include <cstdint>
#include <immintrin.h>

namespace {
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
constexpr uint64_t COLUMN_5678_MASK = ~COLUMN_1234_MASK;

constexpr __m256i MakeM256I(uint64_t a, uint64_t b, uint64_t c, uint64_t d) {
  return std::bit_cast<__m256i>(std::array<uint64_t, 4>{a, b, c, d});
}

inline uint64_t OrTogetherM256I(__m256i a) {
  return static_cast<uint64_t>(_mm256_extract_epi64(a, 0)) |
         static_cast<uint64_t>(_mm256_extract_epi64(a, 1)) |
         static_cast<uint64_t>(_mm256_extract_epi64(a, 2)) |
         static_cast<uint64_t>(_mm256_extract_epi64(a, 3));
}

alignas(32) constexpr __m256i SHIFT_MASKS[6] = {
    MakeM256I(~COLUMN_1_MASK, ~0ULL, ~COLUMN_8_MASK, ~COLUMN_1_MASK),
    MakeM256I(~COLUMN_12_MASK, ~0ULL, ~COLUMN_78_MASK, ~COLUMN_12_MASK),
    MakeM256I(~COLUMN_1234_MASK, ~0ULL, ~COLUMN_5678_MASK, ~COLUMN_1234_MASK),
    MakeM256I(~COLUMN_8_MASK, ~0ULL, ~COLUMN_1_MASK, ~COLUMN_8_MASK),
    MakeM256I(~COLUMN_78_MASK, ~0ULL, ~COLUMN_12_MASK, ~COLUMN_78_MASK),
    MakeM256I(~COLUMN_5678_MASK, ~0ULL, ~COLUMN_1234_MASK, ~COLUMN_5678_MASK)};

alignas(32) constexpr __m256i SHIFTS[3] = {
    MakeM256I(1, 8, 7, 9), MakeM256I(2, 16, 14, 18), MakeM256I(4, 32, 28, 36)};

template <int Dir, int Step> __m256i ShiftBitboard(__m256i bitboard) {
  bitboard = _mm256_and_si256(bitboard, SHIFT_MASKS[Dir * 3 + Step]);
  if constexpr (Dir == 0)
    return _mm256_sllv_epi64(bitboard, SHIFTS[Step]);
  else if constexpr (Dir == 1) {
    return _mm256_srlv_epi64(bitboard, SHIFTS[Step]);
  } else
    return bitboard;
}

template <int Dir>
__m256i GenerateLegalMovesDir(uint64_t player, uint64_t enemy) {
  __m256i emptySquares = _mm256_set1_epi64x(~(player | enemy));

  __m256i player256 = _mm256_set1_epi64x(player);
  __m256i enemy256 = _mm256_set1_epi64x(enemy);

  __m256i iteration = _mm256_or_si256(
      player256, _mm256_and_si256(ShiftBitboard<Dir, 0>(player256), enemy256));

  enemy256 = _mm256_and_si256(ShiftBitboard<Dir, 0>(enemy256), enemy256);

  iteration = _mm256_or_si256(
      iteration, _mm256_and_si256(ShiftBitboard<Dir, 1>(iteration), enemy256));

  enemy256 = _mm256_and_si256(ShiftBitboard<Dir, 1>(enemy256), enemy256);

  iteration = _mm256_or_si256(
      iteration, _mm256_and_si256(ShiftBitboard<Dir, 2>(iteration), enemy256));

  return _mm256_and_si256(
      emptySquares,
      ShiftBitboard<Dir, 0>(_mm256_andnot_si256(player256, iteration)));
}

template <int Dir>
__m256i GenerateEnemyMaskForMoveDir(uint64_t move, uint64_t player,
                                    uint64_t enemy) {
  __m256i move256 = _mm256_set1_epi64x(move);
  __m256i player256 = _mm256_set1_epi64x(player);
  __m256i enemy256 = _mm256_set1_epi64x(enemy);

  __m256i iteration = _mm256_or_si256(
      move256, _mm256_and_si256(ShiftBitboard<Dir, 0>(move256), enemy256));

  enemy256 = _mm256_and_si256(ShiftBitboard<Dir, 0>(enemy256), enemy256);

  iteration = _mm256_or_si256(
      iteration, _mm256_and_si256(ShiftBitboard<Dir, 1>(iteration), enemy256));

  enemy256 = _mm256_and_si256(ShiftBitboard<Dir, 1>(enemy256), enemy256);

  iteration = _mm256_or_si256(
      iteration, _mm256_and_si256(ShiftBitboard<Dir, 2>(iteration), enemy256));

  iteration = _mm256_xor_si256(iteration, move256);

  iteration = _mm256_andnot_si256(
      _mm256_cmpeq_epi64(
          _mm256_and_si256(ShiftBitboard<Dir, 0>(iteration), player256),
          _mm256_setzero_si256()),
      iteration);

  return iteration;
}
} // namespace

uint64_t MoveGenerator::GenerateMoves(uint64_t player, uint64_t enemy) {
  return OrTogetherM256I(
      _mm256_or_si256(GenerateLegalMovesDir<0>(player, enemy),
                      GenerateLegalMovesDir<1>(player, enemy)));
}

uint64_t MoveGenerator::GenerateEnemyMaskForMove(uint64_t move, uint64_t player,
                                                 uint64_t enemy) {
  return OrTogetherM256I(
      _mm256_or_si256(GenerateEnemyMaskForMoveDir<0>(move, player, enemy),
                      GenerateEnemyMaskForMoveDir<1>(move, player, enemy)));
}
