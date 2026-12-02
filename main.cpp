#include <cstdint>
#include <iostream>

constexpr uint64_t LEFT_BORDER_MASK = 0x101010101010101;
constexpr uint64_t RIGHT_BORDER_MASK = 0x8080808080808080;
constexpr uint64_t UP_BORDER_MASK = 0xff;
constexpr uint64_t DOWN_BORDER_MASK = 0xff00000000000000;

void PrintBitBoard(uint64_t bitboard) {
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      std::cout << (bitboard & 1);
      bitboard >>= 1;
    }
    std::cout << '\n';
  }
}

constexpr uint64_t GenerateMoveShift(uint64_t player, uint64_t dir) {
  if (dir == 1)
    return (player & ~RIGHT_BORDER_MASK) << 1;
  if (dir == 2)
    return (player & ~LEFT_BORDER_MASK) >> 1;
  if (dir == 3)
    return (player & ~DOWN_BORDER_MASK) << 8;
  if (dir == 4)
    return (player & ~UP_BORDER_MASK) >> 8;
  if (dir == 5)
    return (player & ~(DOWN_BORDER_MASK | LEFT_BORDER_MASK)) << 7;
  if (dir == 6)
    return (player & ~(UP_BORDER_MASK | RIGHT_BORDER_MASK)) >> 7;
  if (dir == 7)
    return (player & ~(DOWN_BORDER_MASK | RIGHT_BORDER_MASK)) << 9;
  if (dir == 8)
    return (player & ~(UP_BORDER_MASK | LEFT_BORDER_MASK)) >> 9;
  else
    return player;
}

constexpr uint64_t GenerateLegalMovesDir(uint64_t player, uint64_t enemy,
                                         uint64_t dir) {
  uint64_t legalMoves = 0;
  uint64_t emptySquares = ~(player | enemy);

  uint64_t iteration =
      GenerateMoveShift(GenerateMoveShift(player, dir) & enemy, dir);

  legalMoves |= iteration & emptySquares;
  iteration = GenerateMoveShift(iteration & enemy, dir);
  legalMoves |= iteration & emptySquares;
  iteration = GenerateMoveShift(iteration & enemy, dir);
  legalMoves |= iteration & emptySquares;
  iteration = GenerateMoveShift(iteration & enemy, dir);
  legalMoves |= iteration & emptySquares;
  iteration = GenerateMoveShift(iteration & enemy, dir);
  legalMoves |= iteration & emptySquares;
  iteration = GenerateMoveShift(iteration & enemy, dir);
  legalMoves |= iteration & emptySquares;
  iteration = GenerateMoveShift(iteration & enemy, dir);

  return legalMoves;
}

constexpr uint64_t GenerateMoves(uint64_t player, uint64_t enemy) {

  uint64_t legalMoves = 0;

  legalMoves |= GenerateLegalMovesDir(player, enemy, 1);
  legalMoves |= GenerateLegalMovesDir(player, enemy, 2);
  legalMoves |= GenerateLegalMovesDir(player, enemy, 3);
  legalMoves |= GenerateLegalMovesDir(player, enemy, 4);
  legalMoves |= GenerateLegalMovesDir(player, enemy, 5);
  legalMoves |= GenerateLegalMovesDir(player, enemy, 6);
  legalMoves |= GenerateLegalMovesDir(player, enemy, 7);
  legalMoves |= GenerateLegalMovesDir(player, enemy, 8);

  return legalMoves;
}

int main() {
  uint64_t white = 0x1008000000, black = 0x810000000;

  PrintBitBoard(GenerateMoves(white, black));

  return 0;
}
