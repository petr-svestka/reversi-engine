#pragma once

#include <cstdint>
#include <vector>

enum TTFlag { EXACT, LOWER_BOUND, UPPER_BOUND };

struct TTEntry {
  uint64_t player = 0;
  uint64_t enemy = 0;
  int16_t score = 0;
  uint8_t bestMove = 64;
  uint8_t depth = 0;
  TTFlag flag = EXACT;

  TTEntry() = default;

  TTEntry(uint64_t player, uint64_t enemy, int16_t score, uint8_t bestMove,
          uint8_t depth, TTFlag flag)
      : player(player), enemy(enemy), score(score), bestMove(bestMove),
        depth(depth), flag(flag) {}
};

class TranspositionTable {
private:
  std::vector<TTEntry> table;
  uint64_t indexMask;

public:
  TranspositionTable(uint64_t sizeInMB);

  void Store(const TTEntry &ttEntry);

  TTEntry *Probe(uint64_t player, uint64_t enemy);
};
