#include "MoveGenerator.h"
#include "searcher.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

void PrintBitBoard(uint64_t bitboard) {
  for (int y = 7; y >= 0; y--) {
    for (int x = 7; x >= 0; x--) {
      std::cout << (bitboard & (1ULL << (8 * y + x)) ? '1' : '0');
    }
    std::cout << '\n';
  }
}

void PrintBoard(uint64_t white, uint64_t black) {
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

std::string MoveToString(uint8_t move) {
  if (move >= 64)
    return "pass";
  return static_cast<char>('a' + 7 - move % 8) + std::to_string(8 - move / 8);
}

uint8_t StringToMove(std::string move) {
  if (move == "pass")
    return 64;
  return static_cast<uint8_t>(7 - (move[0] - 'a') + (7 - (move[1] - '1')) * 8);
}

void SplitString(std::string &input, std::vector<std::string> &array) {
  std::istringstream stream(input);
  std::string token;
  while (stream >> token)
    array.push_back(token);
}

void ApplyMove(char color, uint8_t moveSquare, uint64_t &white,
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

const std::vector<std::string> knownCommands = {"protocol_version",
                                                "name",
                                                "version",
                                                "quit",
                                                "known_command",
                                                "list_commands",
                                                "list_games",
                                                "set_game",
                                                "boardsize",
                                                "clear_board",
                                                "komi",
                                                "play",
                                                "genmove",
                                                "showboard",
                                                "gogui-analyze_commands"};

int main() {
  uint64_t white = 0x1008000000, black = 0x810000000;

  Searcher searcher;

  while (true) {
    std::string commandLine;
    std::getline(std::cin, commandLine);

    for (char &c : commandLine)
      c = std::tolower(c);

    std::vector<std::string> arguments;

    SplitString(commandLine, arguments);

    if (!arguments.empty()) {
      std::cout << "";

      if (arguments[0] == "protocol_version")
        std::cout << "= 2";
      else if (arguments[0] == "name")
        std::cout << "= ReversiEngine";
      else if (arguments[0] == "version")
        std::cout << "= 0.1";
      else if (arguments[0] == "quit") {
        std::cout << "= \n" << std::endl;
        break;
      } else if (arguments[0] == "known_command")
        std::cout << ((std::find(knownCommands.begin(), knownCommands.end(),
                                 arguments[1]) != knownCommands.end())
                          ? "= true"
                          : "= false");
      else if (arguments[0] == "list_commands") {
        std::cout << "= ";
        for (int i = 0; i < knownCommands.size(); i++) {
          std::cout << knownCommands[i];
          if (i < knownCommands.size() - 1)
            std::cout << "\n";
        }

      } else if (arguments[0] == "list_games") {
        std::cout << "= Reversi";
      } else if (arguments[0] == "set_game") {
        if (arguments[1] == "reversi" || arguments[1] == "othello")
          std::cout << "= ";
        else
          std::cout << "? unsupported game";
      } else if (arguments[0] == "boardsize") {
        if (arguments[1] == "8")
          std::cout << "= ";
        else
          std::cout << "? unacceptable size";
      } else if (arguments[0] == "clear_board") {
        white = 0x1008000000;
        black = 0x810000000;
        std::cout << "= ";
      } else if (arguments[0] == "komi")
        std::cout << "= ";
      else if (arguments[0] == "play") {
        ApplyMove(arguments[1][0], StringToMove(arguments[2]), white, black);

        std::cout << "= ";
      } else if (arguments[0] == "genmove") {
        SearchResult searchResult;
        if (arguments[1][0] == 'w')
          searchResult = searcher.StartSearch(white, black);
        else if (arguments[1][0] == 'b')
          searchResult = searcher.StartSearch(black, white);

        ApplyMove(arguments[1][0], searchResult.move, white, black);

        std::cout << "= " << MoveToString(searchResult.move);
      } else if (arguments[0] == "showboard") {
        std::cout << "= \n";
        PrintBoard(white, black);

      } else if (arguments[0] == "gogui-analyze_commands")
        std::cout << "= bwboard/Sync Board/showboard";
      else
        std::cout << "? uknown command";

      std::cout << "\n" << std::endl;
    }
  }
  return 0;
}
