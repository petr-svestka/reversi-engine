#include "searcher.h"
#include "MoveGenerator.h"
#include "transpositionTable.h"
#include <bit>
#include <cstdint>

uint64_t Searcher::Search(int depth, uint64_t player, uint64_t enemy) {

  if (depth >= 3) {
    TTEntry *ttEntry = TT.Probe(player, enemy);
    if (ttEntry != nullptr && ttEntry->depth == depth)
      return ttEntry->nodes;
  }

  uint64_t moves = MoveGenerator::GenerateMoves(player, enemy);
  uint64_t count = 0;

  if (moves == 0) {
    if (depth == 1 || !MoveGenerator::GenerateMoves(enemy, player))
      return 1;
    return Search(depth - 1, enemy, player);
  }

  if (depth == 1)
    return std::popcount(moves);

  while (moves != 0) {
    uint64_t move = moves & -moves;
    moves ^= move;

    uint64_t enemyToFlipMask =
        MoveGenerator::GenerateEnemyMaskForMove(move, player, enemy);

    int moveSquare = std::countr_zero(move);

    count += Search(depth - 1, enemy ^ enemyToFlipMask,
                    player ^ move ^ enemyToFlipMask);
  }

  if (depth >= 3)
    TT.Store(player, enemy, count, depth);

  return count;
}
