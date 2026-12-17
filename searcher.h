#pragma once

#include "transpositionTable.h"
#include <cstdint>

struct NodeResult {
  uint8_t move = 0;
  int16_t score = 0;

  NodeResult() = default;

  NodeResult(uint8_t move, int16_t score) : move(move), score(score) {}
};

struct SearchResult {
  uint8_t move = 0;
  int16_t score = 0;
  uint8_t depth = 0;

  SearchResult() = default;

  SearchResult(uint8_t move, int16_t score, uint8_t depth)
      : move(move), score(score), depth(depth) {}
};

class Searcher {
private:
  TranspositionTable TT{16};

  NodeResult Search(uint8_t depth, uint64_t player, uint64_t enemy,
                    int16_t alpha, int16_t beta);

  SearchResult SearchRoot(uint8_t depth, uint64_t player, uint64_t enemy);

public:
  SearchResult StartSearch(uint64_t player, uint64_t enemy);
};
