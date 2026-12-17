#include "helper.h"
#include "searcher.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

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

    Helper::SplitString(commandLine, arguments);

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
        Helper::ApplyMove(arguments[1][0], Helper::StringToMove(arguments[2]),
                          white, black);

        std::cout << "= ";
      } else if (arguments[0] == "genmove") {
        SearchResult searchResult;
        if (arguments[1][0] == 'w')
          searchResult = searcher.StartSearch(white, black);
        else if (arguments[1][0] == 'b')
          searchResult = searcher.StartSearch(black, white);

        Helper::ApplyMove(arguments[1][0], searchResult.move, white, black);

        std::cout << "= " << Helper::MoveToString(searchResult.move);
      } else if (arguments[0] == "showboard") {
        std::cout << "= \n";
        Helper::PrintBoard(white, black);

      } else if (arguments[0] == "gogui-analyze_commands")
        std::cout << "= bwboard/Sync Board/showboard";
      else
        std::cout << "? uknown command";

      std::cout << "\n" << std::endl;
    }
  }
  return 0;
}
