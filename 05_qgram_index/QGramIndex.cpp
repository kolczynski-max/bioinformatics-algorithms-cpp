#include "QGramIndex.hpp"
#include "a5_util.hpp"
#include <iostream>

QGramIndex::QGramIndex(const std::string& text, const uint8_t q) 
    : text_(text)                                                               
    , q_(q) 
    , dir_((1<<2*q), 0)                               // Initialisierung auf 0    SIGMA = {A,C,G,T}, |SIGMA| = 4   //alt.:  pow(4,q) 4^q   dir_size = pow(4,q);
    , sa_(text.length() - q + 1, 0)                   // ist das immer die größe?  sa_size  = text_length - q + 1; 
    {

    if (q < 1 || q > 13){
        throw std::invalid_argument("invalid query length");
    }
    
    int t_length = text.length();                           
   
    // qGramme zählen
    const std::string first_qgram = text.substr(0,q);                 
    uint32_t j = hash(first_qgram);                                  
    previous_ = j;  
    dir_[j] ++; 
    for (int i = 1; i <= t_length - q; i++){                                   
        int j = hashNext(previous_, text[i+q-1]);
        previous_ = j; 
        dir_[j]++; 
    }

    // Kummulative Summe bilden
    for (int j = 1; j < (1<<2*q_); j++){
        dir_[j] += dir_[j-1];  
    }       
    
    // vorkommen einsortieren,  sa befüllen                                     
    uint32_t k = hash(first_qgram);                                  
    previous_ = k; 
    dir_[k] --;  
    sa_[dir_[k]] = 0;                                                              
    for (int i = 1; i <= t_length - q; i++){                                       
        int j = hashNext(previous_, text[i+q-1]);
        previous_ = j; 
        dir_[j] --; 
        sa_[dir_[j]] = i;    
    }
}

uint32_t QGramIndex::hash(const std::string& qgram) const {

    if (!(qgram.size() == q_)){
        throw std::invalid_argument("invalid qgram length");
    }

    uint32_t hash_value = 0;
    for (int i = 0; i < q_; i++){
        hash_value <<= 2;
        hash_value |= ordValue(qgram[i]); 
    }  
    return hash_value; 
}

uint32_t QGramIndex::hashNext(const uint32_t prev_hash, const char new_pos) const{       
    uint32_t next_hash = prev_hash;  
    next_hash <<= 2; 
    next_hash |= ordValue(new_pos); 
    unsigned mask = ~0 << 2 * q_;                                                         
    next_hash &= ~mask;                                                                   // verUNDen schneidet einfach vorne alles ab, der rest bleibt so wie er ist 
    return next_hash; 
}

uint8_t QGramIndex::getQ() const {
    return q_;
}

const std::string& QGramIndex::getText() const {
    return text_;
}

std::vector<uint32_t> QGramIndex::getHits(const uint32_t h) const {

    if (h < 0 || h > (1<<2*q_) -1) {
        throw std::invalid_argument("hash value of q gram is out of range");                      // range is  sigma^q -1 
    }

    std::vector<uint32_t> hits{};     

    int sa_size = sa_.size(); 
    if(h == (1<<2*q_) - 1){                                                               // Ausnahme: last entry in dir                                                              
        for (int i = dir_[h]; i <= sa_size -1; i++){                                      // wenn dir_[h] >= sa_.size() wird for-loop nicht ausgeführt. Ist das so?
            hits.push_back(sa_[i]);                
        }             
        return hits;     
    } 

    if((dir_[h] == dir_[h+1])){                                                            // h kommt nicht vor
        return hits; 
    }              

    for (int i = dir_[h]; i < dir_[h+1]; i++) {                                            // h kommt vor
        hits.push_back(sa_[i]);
    }                       
    return hits;                                                  
}