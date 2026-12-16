#include "searcher.h"
#include "MoveGenerator.h"
#include "transpositionTable.h"
#include <bit>
#include <cstdint>

NodeResult Searcher::Search(uint8_t depth, uint64_t player, uint64_t enemy) {
  if (depth <= 0)
    return {64,
            static_cast<int8_t>(std::popcount(player) - std::popcount(enemy))};

  if (depth >= 3) {
    TTEntry *ttEntry = TT.Probe(player, enemy);
    if (ttEntry != nullptr && ttEntry->depth >= depth)
      return {ttEntry->bestMove, ttEntry->score};
  }

  uint64_t moves = MoveGenerator::GenerateMoves(player, enemy);

  if (moves == 0) {
    if (!MoveGenerator::GenerateMoves(enemy, player))
      return {64, static_cast<int8_t>(std::popcount(player) -
                                      std::popcount(enemy))};
    return {64, static_cast<int8_t>(-Search(depth, enemy, player).score)};
  }

  int8_t bestScore = -127;
  uint8_t bestMove = 64;

  while (moves != 0) {
    uint64_t move = moves & -moves;
    moves ^= move;

    uint64_t enemyToFlipMask =
        MoveGenerator::GenerateEnemyMaskForMove(move, player, enemy);

    int8_t newScore = -Search(depth - 1, enemy ^ enemyToFlipMask,
                              player ^ move ^ enemyToFlipMask)
                           .score;

    if (newScore > bestScore) {
      bestScore = newScore;
      bestMove = std::countr_zero(move);
    }
  }

  if (depth >= 3)
    TT.Store({player, enemy, bestScore, bestMove, depth});

  return {bestMove, bestScore};
}

SearchResult Searcher::StartSearch(uint64_t player, uint64_t enemy) {
  int8_t bestScore = -127;
  uint8_t bestMove = 64;

  NodeResult nodeResult = Search(7, player, enemy);

  return {nodeResult.move, nodeResult.score, 7};
}
