#include "zobrist.h"
#include <cstdint>
#include <random>

namespace {
uint64_t GetRandom64() {
  static std::mt19937_64 generator(123456);
  static std::uniform_int_distribution<uint64_t> distribution;
  return distribution(generator);
}
} // namespace

const Zobrist::HashTable Zobrist::stoneHashes = Zobrist::GenerateHashes();
const uint64_t Zobrist::sideToMoveHash = GetRandom64();

Zobrist::HashTable Zobrist::GenerateHashes() {
  Zobrist::HashTable table;

  for (int i = 0; i < 2; i++)
    for (int j = 0; j < 64; j++)
      table[i][j] = GetRandom64();

  return table;
}
uint64_t Zobrist::CalculatePositionHash(uint64_t white, uint64_t black,
                                        bool isWhite) {
  uint64_t zobrist = isWhite ? Zobrist::sideToMoveHash : 0;

  while (white != 0) {
    zobrist ^= Zobrist::stoneHashes[1][std::countr_zero(white)];
    white &= white - 1;
  }

  while (black != 0) {
    zobrist ^= Zobrist::stoneHashes[0][std::countr_zero(black)];
    black &= black - 1;
  }

  return zobrist;
}
