#pragma once

#include <cstdint>
#include <vector>

struct TTEntry {
  uint64_t player = 0;
  uint64_t enemy = 0;
  int8_t score = 0;
  uint8_t bestMove = 0;
  uint8_t depth = 0;

  TTEntry() = default;

  TTEntry(uint64_t player, uint64_t enemy, int8_t score, uint8_t bestMove,
          uint8_t depth)
      : player(player), enemy(enemy), score(score), bestMove(bestMove),
        depth(depth) {}
};

class TranspositionTable {
private:
  std::vector<TTEntry> table;
  uint64_t indexMask;

public:
  TranspositionTable(uint64_t sizeInMB);

  void Store(TTEntry ttEntry);

  TTEntry *Probe(uint64_t player, uint64_t enemy);
};
