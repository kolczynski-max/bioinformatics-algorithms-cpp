// #include "a5_util.hpp"    // needed? 
#include "QGramIndex.hpp"
#include <iostream>

// how to read in the genome file? 

int main(int argc, const char* argv[]){
    if (!(argc == 3)){
        std::invalid_argument("must enter two arguments"); // warum wird das nicht geprinted? 
        return 1; 
    } 
    const std::string query = argv[2];
    const std::string text = argv[1];
    const uint8_t q = query.size();                
    QGramIndex QGI(text, q);                                             //std::cout << '\n' << QGI.getText() << '\n'; 
    std::vector<uint32_t> hits = QGI.getHits(QGI.hash(query));           // was ist unterschied zu QGramIndex::getHits  //     // alternaitve uint32_t h = QGI.hash(query);  
        
    // Commandline Output: 
    std::cout << query << ": ";
    int hits_size = hits.size();  
    for (int i = 0; i < hits_size; i++) std::cout << hits[i] << ' '; 
    std::cout << '\n'; 
    return 0;
}
