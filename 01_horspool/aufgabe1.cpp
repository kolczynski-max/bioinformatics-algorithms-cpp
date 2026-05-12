#include "aufgabe1.h"
#include <iostream>
 
void Horspool::setPattern(const std::string& pat){

  pattern_ = pat;
  const uint32_t m = pat.length();   

  for (uint32_t &x: lookupTable_){  
    x = m; 
  }

  // * 
  for (uint8_t j = 0; j < (m-1); j++){             // bis zum vorletzten Zeichen   
    if(pat[j] == '?'){
      for (uint32_t &x: lookupTable_){
        x = m - (j+1);                              // warum i+1    
      } 
    }else{
      lookupTable_[pat[j]] = m - (j+1);            // was heißt das hier, pat[j] oder nur j? 
    }      
  }
   /// braucht man das? 
  lookupTable_[63] = 1;                            // ASCII Index von '?'  // when "last_char" in text-infix is wildcard only shift by One (always? )
}

uint32_t Horspool::getShift_(const char last_char) const{    // get the shift distance from the lookup-table
  return lookupTable_[last_char];
}

const std::string& Horspool::getPattern() const{
  return pattern_;
}

std::vector<size_t> Horspool::getHits(const std::string& text) const{

  std::vector<size_t> hits;                         //  wie hits initislisieren? hits() oder hits{}
  const size_t m = pattern_.length();     
  const size_t n = text.length(); 

  if (text == "" || pattern_ == "" || m > n) {
    return hits;                                    // empty 
  }

  size_t pos = 0;                                   // position in the text
  size_t j;                                         // index for every infix-alignment
  while (pos <= n - m){                             // go through text
    alignCheck_(pos);                               // what position are we looking at                                        
    j = m;                                          // compare text-infix with pattern
    while(j > 0 && match_or_wildcard(pos, j, text)){
      j--; 
    }
    if (j == 0){
      hits.push_back(pos);
    }  
    pos = pos + getShift_(text[pos + (m - 1)]); // update position of text (shift)
  }
  return hits;
}

// helper function
bool Horspool::match_or_wildcard(const size_t text_pos, const size_t infix_pos, const std::string& text) const{
  bool match = text[text_pos + (infix_pos - 1)] == pattern_[infix_pos - 1];
  bool wildcard = text[text_pos + (infix_pos - 1)] == '?' || pattern_[infix_pos - 1] == '?'; 
  return match || wildcard; 
}  




// * 
// if pattern contains wildcard(s) update lookup-table for all characters to the new max. shift distance considering wildcards in pattern
// update the shift distance for characters contained in  pattern
// von hinten machen?