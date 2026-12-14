#pragma once

#include <array>
#include <cstdint>

namespace Zobrist {
using HashTable = std::array<std::array<uint64_t, 64>, 2>;

extern const HashTable stoneHashes;
extern const uint64_t sideToMoveHash;

HashTable GenerateHashes();

uint64_t CalculatePositionHash(uint64_t white, uint64_t black, bool isWhite);
} // namespace Zobrist
