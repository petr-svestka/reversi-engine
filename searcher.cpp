#include "searcher.h"
#include "MoveGenerator.h"
#include "helper.h"
#include "transpositionTable.h"
#include <bit>
#include <cstdint>
#include <iostream>

NodeResult Searcher::Search(uint8_t depth, uint64_t player, uint64_t enemy,
                            int8_t alpha, int8_t beta) {
  if (depth <= 0)
    return {64,
            static_cast<int8_t>(std::popcount(player) - std::popcount(enemy))};

  int8_t originalAlpha = alpha;
  uint8_t ttMoveSquare = 64;

  if (depth >= 3) {
    TTEntry *ttEntry = TT.Probe(player, enemy);
    if (ttEntry != nullptr) {
      if (ttEntry->depth >= depth &&
          (ttEntry->flag == EXACT ||
           ttEntry->flag == LOWER_BOUND && ttEntry->score >= beta ||
           ttEntry->flag == UPPER_BOUND && ttEntry->score <= alpha)) {
        return {ttEntry->bestMove, ttEntry->score};
      }
      ttMoveSquare = ttEntry->bestMove;
    }
  }

  uint64_t moves = MoveGenerator::GenerateMoves(player, enemy);

  if (moves == 0) {
    if (!MoveGenerator::GenerateMoves(enemy, player))
      return {64, static_cast<int8_t>(std::popcount(player) -
                                      std::popcount(enemy))};
    return {64, static_cast<int8_t>(
                    -Search(depth, enemy, player, -beta, -alpha).score)};
  }

  int8_t bestScore = -127;
  uint8_t bestMove = 64;

  uint64_t ttMove = ttMoveSquare < 64 ? (1ULL << ttMoveSquare) : 0;

  while (moves != 0) {
    uint64_t move;
    if (ttMove) {
      move = ttMove;
      ttMove = 0;
    } else
      move = moves & -moves;
    moves ^= move;

    uint64_t enemyToFlipMask =
        MoveGenerator::GenerateEnemyMaskForMove(move, player, enemy);

    int8_t newScore = -Search(depth - 1, enemy ^ enemyToFlipMask,
                              player ^ move ^ enemyToFlipMask, -beta, -alpha)
                           .score;

    if (newScore > bestScore) {
      bestScore = newScore;
      bestMove = std::countr_zero(move);
    }

    alpha = std::max(alpha, newScore);
    if (alpha >= beta)
      break;
  }

  if (depth >= 3) {
    if (bestScore <= originalAlpha)
      TT.Store({player, enemy, bestScore, bestMove, depth, UPPER_BOUND});
    else if (bestScore >= beta)
      TT.Store({player, enemy, bestScore, bestMove, depth, LOWER_BOUND});
    else
      TT.Store({player, enemy, bestScore, bestMove, depth, EXACT});
  }

  return {bestMove, bestScore};
}

SearchResult Searcher::StartSearch(uint64_t player, uint64_t enemy) {
  int8_t bestScore = -127;
  uint8_t bestMove = 64;
  uint8_t reachedDepth = 0;

  auto startTime = Helper::GetUnixTimestampMs();

  for (int i = 1; i <= std::max(1, std::popcount(~(player | enemy))); i++) {
    NodeResult nodeResult = Search(i, player, enemy, -127, 127);

    std::cerr << "# Depth: " << i << " "
              << (Helper::GetUnixTimestampMs() - startTime) << "ms \n";

    bestMove = nodeResult.move;
    bestScore = nodeResult.score;
    reachedDepth = i;

    if (Helper::GetUnixTimestampMs() - startTime >= 200)
      break;
  }

  return {bestMove, bestScore, reachedDepth};
}
