#pragma once

#include <cstdint>

class Searcher {
private:
  uint64_t zobristHash = 0;

public:
  uint64_t Search(int depth, uint64_t player, uint64_t opponent,
                  uint64_t zobrist, bool isWhite);
};
