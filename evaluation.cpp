#include "evaluation.h"
#include "MoveGenerator.h"
#include <bit>
#include <cstdint>

namespace {
constexpr uint64_t CORNERS_MASK = 0x8100000000000081ULL;
} // namespace

int16_t Evaluation::Evaluate(uint64_t player, uint64_t enemy) {
  int playerStoneCount = std::popcount(player);
  int enemyStoneCount = std::popcount(enemy);
  int stoneDiff = static_cast<int16_t>(playerStoneCount - enemyStoneCount);

  if ((player | enemy) == 0xFFFFFFFFFFFFFFFFULL)
    return (stoneDiff > 0 ? 30000 : (stoneDiff < 0 ? -30000 : 0)) + stoneDiff;

  uint64_t playerMoves = MoveGenerator::GenerateMoves(player, enemy);
  uint64_t enemyMoves = MoveGenerator::GenerateMoves(enemy, player);

  if ((playerMoves | enemyMoves) == 0)
    return (stoneDiff > 0 ? 30000 : (stoneDiff < 0 ? -30000 : 0)) + stoneDiff;

  int16_t stoneCountHeuristic = (playerStoneCount - enemyStoneCount) * 100 /
                                (playerStoneCount + enemyStoneCount);

  int16_t cornerOccupancyHeuristic =
      25 * (std::popcount(player & CORNERS_MASK) -
            std::popcount(enemy & CORNERS_MASK));

  uint64_t emptySquares = ~(player | enemy);
  uint64_t emptyCornersClosenessMask =
      ((emptySquares & 0x1ULL) ? 0x302ULL : 0ULL) |
      ((emptySquares & 0x80ULL) ? 0xC040ULL : 0ULL) |
      ((emptySquares & 0x8000000000000000ULL) ? 0x40C0000000000000ULL : 0ULL) |
      ((emptySquares & 0x0100000000000000ULL) ? 0x203000000000000ULL : 0ULL);

  int16_t cornerClosenessHeuristic =
      -12 * (std::popcount(player & emptyCornersClosenessMask) -
             std::popcount(enemy & emptyCornersClosenessMask));

  int playerMovesCount = std::popcount(playerMoves);
  int enemyMovesCount = std::popcount(enemyMoves);
  int16_t mobilityHeuristic = (playerMovesCount - enemyMovesCount) * 100 /
                              (playerMovesCount + enemyMovesCount);

  int16_t score = stoneCountHeuristic + 80 * cornerOccupancyHeuristic +
                  38 * cornerClosenessHeuristic + 8 * mobilityHeuristic;
  return score;
}
