#include "transpositionTable.h"
#include <cstdint>

TranspositionTable::TranspositionTable(uint64_t sizeInMB) {
  uint64_t byteCount = sizeInMB * 1024ULL * 1024ULL;
  uint64_t maxEntryCount = byteCount / sizeof(TTEntry);

  uint64_t entryCount = std::bit_floor(maxEntryCount);

  table.resize(entryCount);
  indexMask = entryCount - 1;
}

void TranspositionTable::Store(uint64_t key, uint64_t nodes, uint8_t depth) {
  uint64_t index = key & indexMask;

  if (table[index].key == 0 || table[index].key == key ||
      table[index].depth <= depth) {
    table[index].key = key;
    table[index].nodes = nodes;
    table[index].depth = depth;
  }
}

TTEntry *TranspositionTable::Probe(uint64_t key) {
  TTEntry *entry = &table[key & indexMask];

  if (entry->key == key)
    return entry;

  return nullptr;
}
