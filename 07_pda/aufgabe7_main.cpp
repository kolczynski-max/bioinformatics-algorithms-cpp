#include "PDA.hpp"
#include <iostream>

int main (int argc, const char* argv[]){

    if(!(argc == 2)){
        std::cout << '\n' << "error: invalid Input, must enter five argumets" << '\n' << '\n';
        return 1;
    }

    std::string sequence = argv[1]; 
    for (int i = 0; i < sequence.length(); i++){
        if(!(sequence[i] == 'a' || sequence[i] == 'u' || sequence[i] == 'g' || sequence[i] == 'c')) {
            std::cout << "FAIL" << '\n'; 
            return 1;
        }
    }    

    sequence.push_back('$'); 
    PDA Automat; 
    PDA::State state; 
    for (int i = 0; i < sequence.length(); i++){
        state = Automat.next(sequence[i]); 
        if (state == PDA::State::FAIL){
            std::cout << "FAIL" << '\n'; 
            return 1; 
        }
        if (state == PDA::State::SUCCESS){
            std::cout << "ACCEPT" << '\n';  
            return 0; 
        }
    }
}