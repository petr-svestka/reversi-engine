#include "searcher.h"
#include "zobrist.h"
#include <cstdint>
#include <iostream>

void PrintBitBoard(uint64_t bitboard) {
  for (int y = 7; y >= 0; y--) {
    for (int x = 7; x >= 0; x--) {
      std::cout << (bitboard & (1ULL << (8 * y + x)) ? '1' : '0');
    }
    std::cout << '\n';
  }
}

int main() {
  uint64_t white = 0x1008000000, black = 0x810000000;

  Searcher searcher;

  for (int i = 1; i <= 12; i++)
    std::cout << i << ": "
              << searcher.Search(
                     i, black, white,
                     Zobrist::CalculatePositionHash(white, black, false), false)
              << '\n';

  return 0;
}
