#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace Helper {
uint64_t GetUnixTimestampMs();

void PrintBitBoard(uint64_t bitboard);

void PrintBoard(uint64_t white, uint64_t black);

std::string MoveToString(uint8_t move);

uint8_t StringToMove(std::string move);

void SplitString(std::string &input, std::vector<std::string> &array);

void ApplyMove(char color, uint8_t moveSquare, uint64_t &white,
               uint64_t &black);
} // namespace Helper
