#include "transpositionTable.h"
#include <cstdint>
#include <immintrin.h>

TranspositionTable::TranspositionTable(uint64_t sizeInMB) {
  uint64_t byteCount = sizeInMB * 1024ULL * 1024ULL;
  uint64_t maxEntryCount = byteCount / sizeof(TTEntry);

  uint64_t entryCount = std::bit_floor(maxEntryCount);

  table.resize(entryCount);
  indexMask = entryCount - 1;
}

void TranspositionTable::Store(uint64_t player, uint64_t enemy, uint64_t nodes,
                               uint8_t depth) {
  uint64_t key = _mm_crc32_u64(_mm_crc32_u64(0, player), enemy);
  uint64_t index = key & indexMask;

  if (table[index].player == 0 ||
      (table[index].player == player && table[index].enemy == enemy) ||
      table[index].depth <= depth) {
    table[index].player = player;
    table[index].enemy = enemy;
    table[index].nodes = nodes;
    table[index].depth = depth;
  }
}

TTEntry *TranspositionTable::Probe(uint64_t player, uint64_t enemy) {
  uint64_t key = _mm_crc32_u64(_mm_crc32_u64(0, player), enemy);
  TTEntry *entry = &table[key & indexMask];

  if (entry->player == player && entry->enemy == enemy)
    return entry;

  return nullptr;
}
