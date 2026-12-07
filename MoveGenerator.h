#pragma once

#include <cstdint>
namespace MoveGenerator {
uint64_t GenerateMoves(uint64_t player, uint64_t enemy);

uint64_t GenerateEnemyMaskForMove(uint64_t move, uint64_t player,
                                  uint64_t enemy);
} // namespace MoveGenerator
