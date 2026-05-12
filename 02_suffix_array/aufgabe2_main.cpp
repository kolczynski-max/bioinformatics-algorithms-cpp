#include "aufgabe2.hpp"
#include <iostream>

int main(int argc, const char* argv[]){
  std::vector<uint32_t> sa{};
  std::vector<uint32_t> hits{};
  
  if(argc == 1){
    std::cout << "unexpected input /n";
    return 1;
  }

  if(argc == 2){
	  construct(sa, argv[1]);
    for (uint32_t i =  0 ; i < sa.size() ; i++){
      std::cout << sa[i] << '\n';
    }
    return 0;
  }

  else{                                                   
    construct(sa, argv[1]);
    for (uint32_t i = 2 ; i < argc; i++){
      find(argv[i], sa, argv[1], hits);
      std::cout << argv[i] << ": ";
      for (uint32_t  i = 0; i < hits.size(); i++){
        std::cout << hits[i] << ' ';
      }
      std::cout << '\n';
    }
    return 0; 
  }
}