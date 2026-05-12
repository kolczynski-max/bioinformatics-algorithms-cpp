#include "Alignment.hpp" 

aggactagagctgca
||||||  |||| 
agctcatagga-gca 

match: 5 
mismatch: -3 || -2 || -1 
gap: -1


Alignment::Alignment(const std::string& seq_v, const std::string& seq_h){
  seq_v_ = seq_v;
  seq_h_ = seq_h;
}

void Alignment::compute(const int match, const int mismatch, const int gap, const bool local_align){  // local_align = true ?

  compute_check_ = true;
  const uint32_t n  = seq_v_.length();
  const uint32_t m  = seq_h_.length();

  std::vector<int> score_rows (m + 1, 0);
  std::vector<std::vector<int>> score_matrix (n + 1, score_rows);
  std::vector<char> tb_rows(m + 1, 'n');
  std::vector<std::vector<char>> tb_matrix(n+1, tb_rows);

  // Inititialisierung
  score_matrix [0][0] = 0;                                              // kann, muss aber nicht
  tb_matrix    [0][0] = 'n';
  if (local_align == false){                                            // Global Alignment
    for (int i = 0; i <= m; i++) {score_matrix [0][i]  = i * gap;}   
    for (int j = 0; j <= n; j++) {score_matrix [j][0]  = j * gap;}   
    for (int i = 1; i <= m; i++) {tb_matrix [0][i] = 'h';}            
    for (int j = 1; j <= n; j++) {tb_matrix [j][0] = 'v';}           
    } 
  else {                                                               // Local Alignment      
    for (int i = 0; i <= m; i++) {score_matrix [0][i]  = 0;}  
    for (int j = 0; j <= n; j++) {score_matrix [j][0]  = 0;}   
    // tb_matrix initialiserung überflüssig
  }

  // Compute the rest of the score matrix and the traceback matrix
  int s;                             // score for match or mismatch
  for (int j = 1; j <= n; j++){      // for every row
    for (int i = 1; i <= m; i++){    // for every column in a row

      if (seq_v_[j-1] == seq_h_[i-1]){  // Achtung Index j-1 and i-1, weil wir an die Stelle eines Strings gucken
        s = match;
      } 
      else{
        s = mismatch;
      }

      if (local_align == false){ 
        score_matrix [j][i] = std::max(std::max(score_matrix[j-1][i] + gap, score_matrix[j][i-1] + gap), score_matrix[j-1][i-1] + s);         
      }else {
        score_matrix [j][i] = std::max(std::max(std::max(score_matrix[j-1][i] + gap, score_matrix[j][i-1] + gap), score_matrix[j-1][i-1] + s), 0);  
      }

      if      (score_matrix[j][i] == (score_matrix[j-1][i-1] + s))  {tb_matrix[j][i] = 'd';}
      else if (score_matrix[j][i] == (score_matrix[j-1][i] + gap))  {tb_matrix[j][i] = 'v';} // gap in seq_h
      else if (score_matrix[j][i] == (score_matrix[j][i-1] + gap))  {tb_matrix[j][i] = 'h';} // gap in seq_v
      // note: order of the if-statements important (entries of tb_matrix are ambiguos -> output alignments are ambigous) 
    }
  }

  // find score
  int maximum = 0;
  if (local_align == false) {
    Alignment::score_ = score_matrix[n][m];      // last entry of the matrix (bottom, right)
  }else {
                                                // find the maximum
    for (int j = 0; j <= n; j++){
      for (int i = 0; i <= m; i++){
        if (maximum < score_matrix[j][i]){
          maximum = score_matrix[j][i]; 
        }     
      }
    }
  Alignment::score_ = maximum; // = score_matrix[k][l]
  }


  // traceback, create strings
  a1_.clear();
  a2_.clear();
  gaps_.clear();

  int i = 0; // column
  int j = 0; // row
  // starting position of the traceback

  if (local_align == false) {
    int i = m;
    int j = n;

    while (i > 0 || j > 0){
      if(tb_matrix[j][i] == 'd'){
        a1_.push_back(seq_v_[j-1]);                                          // push.back character des Strings
        a2_.push_back(seq_h_[i-1]);                                          // push.back character des Strings
        if (Alignment::seq_v_[j-1] == Alignment::seq_h_[i-1]){
          gaps_.push_back('|');                                              // push.back "|"
        }else {
          gaps_.push_back(' ');                                              // push.back " "
        }
        i--;
        j--;
      }else if(tb_matrix[j][i] == 'h'){
        a1_.push_back('-');
        a2_.push_back(seq_h_[i-1]);
        gaps_.push_back(' ');
        i--;
      }else if(tb_matrix[j][i] == 'v'){
        a1_.push_back(seq_v_[j-1]);
        a2_.push_back('-');
        gaps_.push_back(' ');
        j--;
      } 
    }

  }else {                                           // Local:  Smith-Waterman

    for (int k = 0; k <= n; k ++){
      for (int l = 0; l <= m; l++){
        if(score_matrix[k][l] == maximum){
          j = k;
          i = l;
        }
      }
    }

    while (score_matrix[j][i] != 0){
      if(tb_matrix[j][i] == 'd'){
        a1_.push_back(seq_v_[j-1]);                                    // push.back character des Strings
        a2_.push_back(seq_h_[i-1]);                                    // push.back character des Strings
        if (Alignment::seq_v_[j-1] == Alignment::seq_h_[i-1]){
          gaps_.push_back('|');                                        // push.back "|"
        }else {
          gaps_.push_back(' ');                                         // push.back " "
        }
        i--;
        j--;
      }else if(tb_matrix[j][i] == 'h'){
        a1_.push_back('-');
        a2_.push_back(seq_h_[i-1]);
        gaps_.push_back(' ');
        i--;
      }else if(tb_matrix[j][i] == 'v'){
        a1_.push_back(seq_v_[j-1]);
        a2_.push_back('-');
        gaps_.push_back(' ');
        j--;
      }
    }
  } 
  reverse(a1_.begin(), a1_.end());
  reverse(a2_.begin(), a2_.end());
  reverse(gaps_.begin(), gaps_.end());
}


int Alignment::getScore() const {
  if(compute_check_ == true) {
    return score_;
  }else {
    throw std::invalid_argument( "compute check failed" );   
    //return 1;
  }
}

void Alignment::getAlignment(std::string& a1, std::string& gaps, std::string& a2) const {

  if(compute_check_ == false) {
    throw std::invalid_argument( "compute check failed" );
  }else if(Alignment::compute_check_ == true) {
    a1 = a1_;
    a2 = a2_;
    gaps = gaps_;
    std::cout << "a1:   " << a1 << '\n';
    std::cout << "gaps: " << gaps << '\n';
    std::cout << "a2:   " << a2 << '\n';
    std::cout << "score: " << score_ << '\n';
  }
}