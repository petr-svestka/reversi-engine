#pragma once

#include <cstdint>
#include <vector>

struct TTEntry {
  uint64_t player;
  uint64_t enemy;
  uint64_t nodes;
  uint8_t depth;
};

class TranspositionTable {
public:
  std::vector<TTEntry> table;
  uint64_t indexMask;

  TranspositionTable(uint64_t sizeInMB);

  void Store(uint64_t player, uint64_t enemy, uint64_t nodes, uint8_t depth);

  TTEntry *Probe(uint64_t player, uint64_t enemy);
};
