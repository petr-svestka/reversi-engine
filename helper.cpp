#include "helper.h"
#include "MoveGenerator.h"
#include <chrono>
#include <iostream>
#include <sstream>

uint64_t Helper::GetUnixTimestampMs() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

void Helper::PrintBitBoard(uint64_t bitboard) {
  for (int y = 7; y >= 0; y--) {
    for (int x = 7; x >= 0; x--) {
      std::cout << (bitboard & (1ULL << (8 * y + x)) ? '1' : '0');
    }
    std::cout << '\n';
  }
}

void Helper::PrintBoard(uint64_t white, uint64_t black) {
  for (int y = 0; y < 8; y++) {
    for (int x = 7; x >= 0; x--) {
      std::cout << (black & (1ULL << (8 * y + x))     ? 'B'
                    : (white & (1ULL << (8 * y + x))) ? 'W'
                                                      : '.');
      if (x > 0)
        std::cout << ' ';
    }
    if (y < 7)
      std::cout << '\n';
  }
}

std::string Helper::MoveToString(uint8_t move) {
  if (move >= 64)
    return "pass";
  return static_cast<char>('a' + 7 - move % 8) + std::to_string(8 - move / 8);
}

uint8_t Helper::StringToMove(std::string move) {
  if (move == "pass")
    return 64;
  return static_cast<uint8_t>(7 - (move[0] - 'a') + (7 - (move[1] - '1')) * 8);
}

void Helper::SplitString(std::string &input, std::vector<std::string> &array) {
  std::istringstream stream(input);
  std::string token;
  while (stream >> token)
    array.push_back(token);
}

void Helper::ApplyMove(char color, uint8_t moveSquare, uint64_t &white,
                       uint64_t &black) {
  if (moveSquare >= 64)
    return;

  uint64_t move = 1ULL << moveSquare;
  uint64_t enemyMaskToFlip = 0;
  if (color == 'w') {
    white |= move;
    enemyMaskToFlip =
        MoveGenerator::GenerateEnemyMaskForMove(move, white, black);
  } else if (color == 'b') {
    black |= move;
    enemyMaskToFlip =
        MoveGenerator::GenerateEnemyMaskForMove(move, black, white);
  }

  white ^= enemyMaskToFlip;
  black ^= enemyMaskToFlip;
}
