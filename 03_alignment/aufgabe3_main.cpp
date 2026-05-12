#include "Alignment.hpp"

int main(int argc, const char* argv[]){
 
  if(!(argc == 3 || argc == 4 || argc == 6 || argc == 7)){      // Invalid Input: 0,1 or more than 5 Parameters
    std::cout << '\n' << "error: invalid Input" << '\n' << '\n';
    return 1;
  }

  if(argc == 3){        // seq1, seq2

    Alignment a(argv[1], argv[2]);
    a.compute(3, -1, -2); // defeault values match = 3, mismatch = -1, gap = -2
    a.getScore();
    std::string gaps;
    std::string a1;
    std::string a2;
    a.getAlignment(a1, gaps, a2);
    return 0;
  }
  
  if(argc == 4){        // seq1, seq2, local

    Alignment a(argv[1], argv[2]);
    a.compute(3, -1, -2, argv[3]); // defeault values match = 3, mismatch = -1, gap = -2
    a.getScore();
    std::string gaps;
    std::string a1;
    std::string a2;
    a.getAlignment(a1, gaps, a2);
    return 0;
  }
  
  if(argc == 6){        // seq1, seq2, match mismatch gap

    Alignment a(argv[1], argv[2]);
    int match = std::stoi(argv[3]);
    int mismatch = std::stoi(argv[4]);
    int gap = std::stoi(argv[5]);
    a.compute(match, mismatch, gap);
    a.getScore();
    std::string gaps;
    std::string a1;
    std::string a2;
    a.getAlignment(a1, gaps, a2);
    return 0;
  } 
  
  if(argc == 7){        // seq1, seq2, match mismatch gap, local

    Alignment a(argv[1], argv[2]);
    int match = std::stoi(argv[3]);
    int mismatch = std::stoi(argv[4]);
    int gap = std::stoi(argv[5]);
    a.compute(match, mismatch, gap, argv[6]);
    a.getScore();
    std::string gaps;
    std::string a1;
    std::string a2;
    a.getAlignment(a1, gaps, a2);
    return 0;
  }
} 
