#include "searcher.h"
#include "MoveGenerator.h"
#include "transpositionTable.h"
#include "zobrist.h"
#include <bit>
#include <cstdint>

uint64_t Searcher::Search(int depth, uint64_t player, uint64_t enemy,
                          uint64_t zobrist, bool isWhite) {
  uint64_t moves = MoveGenerator::GenerateMoves(player, enemy);
  uint64_t count = 0;

  if (moves == 0) {
    if (depth == 1 || !MoveGenerator::GenerateMoves(enemy, player))
      return 1;
    return Search(depth - 1, enemy, player, zobrist ^ Zobrist::sideToMoveHash,
                  !isWhite);
  }

  if (depth == 1)
    return std::popcount(moves);

  if (depth >= 3) {
    TTEntry *ttEntry = TT.Probe(zobrist);
    if (ttEntry != nullptr && ttEntry->key == zobrist &&
        ttEntry->depth == depth)
      return ttEntry->nodes;
  }

  while (moves != 0) {
    uint64_t move = moves & -moves;
    moves ^= move;

    uint64_t enemyToFlipMask =
        MoveGenerator::GenerateEnemyMaskForMove(move, player, enemy);

    int moveSquare = std::countr_zero(move);
    uint64_t nextZobris = 0;
    if (depth >= 4) {
      nextZobris = zobrist ^ Zobrist::sideToMoveHash ^
                   Zobrist::stoneHashes[isWhite][moveSquare];

      uint64_t enemyFlips = enemyToFlipMask;
      while (enemyFlips != 0) {
        int flipSquare = std::countr_zero(enemyFlips);
        enemyFlips &= enemyFlips - 1;
        nextZobris ^= Zobrist::stoneHashes[!isWhite][flipSquare] ^
                      Zobrist::stoneHashes[isWhite][flipSquare];
      }
    }

    count += Search(depth - 1, enemy ^ enemyToFlipMask,
                    player ^ move ^ enemyToFlipMask, nextZobris, !isWhite);
  }

  if (depth >= 3)
    TT.Store(zobrist, count, depth);

  return count;
}
