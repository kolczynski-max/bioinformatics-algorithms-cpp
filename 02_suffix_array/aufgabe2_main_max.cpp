#include "aufgabe2.h"

int main(int argc, const char* argv[]){

  if (argc != 3){
    std::cout << argv[0] << " <TEXT> <PATTERN>" << std::endl;
    return 1;
  }

  std::vector<uint32_t> suffixarray{};
  std::vector<uint32_t>& HITS{};

  // rufe construct auf mit empty suffix array und text als Eingabe
  construct(std::vector<uint32_t> suffixarray, argv[0]);

  // query, sa, text, HITS
  find(argv[2], suffixarray, argv[0], HITS)

  std::cout << "Suffix Array search:\n\n-- Text is: --\n" << argv[1] << "\n-- Hits: --\n";

  for (const auto hit : HITS){
    std::cout << std::string(hit, ' ') << argv[2] << "\n";
  }
  return 0;
}
