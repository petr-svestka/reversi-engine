#pragma once

#include "transpositionTable.h"
#include <cstdint>

class Searcher {
private:
  TranspositionTable TT{16};

public:
  uint64_t Search(int depth, uint64_t player, uint64_t opponent);
};
