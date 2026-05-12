
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

/// Constructor with two sequences
/// Makes an internal copy of the sequences.
void Alignment(const std::string& seq_v, const std::string& seq_h);

/// Compute the aligment (i.e. score and traceback)
/// given the three alignment parameters match, mismatch and gap.
/// If local_align == true, compute the local Smith-Waterman (SW) alignment (extra points), or throw
/// an exception if your implementation does not support SW.
void compute(const int match, const int mismatch, const int gap, const bool local_align = false);

/// Return the score of the alignment;
/// Throws an exception if compute(...) was not called first
int getScore() ;

/// Output alignment into three strings.
/// Gaps are denoted as '-' in sequences.
/// The gap-string uses '|' (match) and ' ' (mismatch/gap).
/// Note: all strings are equal in size
/// e.g.
/// a1:   "IMISSMISSIS-SIPPI-"
/// gaps: " |   ||||||  |||| "
/// a2:   "-M--YMISSISAHIPPIE"
/// , where a1 corresponds to seq1, etc.
/// Throws an exception if compute(...) was not called first
void getAlignment(std::string& a1, std::string& gaps, std::string& a2) ;


int main (){

   using namespace std;

   // private space aus header, hier global

   std::string seq_v_{};
   std::string seq_h_{};

   int score = 0;
   int compute_check = 0;

   // create score matrix as vector of vectors // n+1 rows and n+1 columns (0te Zeile und Spalte)
   std::vector<int> score_rows{};
   std::vector<std::vector<int>> score_matrix{};

   // create traceback matrix as vector of vectors // n+1 rows and n+1 columns (0te Zeile und Spalte)
   std::vector<char> tb_rows{};
   std::vector<std::vector<char>> tb_matrix{};

    int match    =   3;
    int mismatch =  -1;
    int gap      =  -2;

    string s1 = "PAWP";
    string s2 = "ALOAW";

    Alignment(s1, s2);
    compute(match, mismatch, gap, false);

}

// void hinzugefügt
void Alignment (const std::string& seq_v, const std::string& seq_h) {
  std::string seq_v_ = seq_v;
  std::string seq_h_ = seq_h;
}

// compute the score matrix and the traceback matrix // default match = 3, mismatch = -1, gap = -2  // s. int main(){}
void compute(const int match, const int mismatch, const int gap, const bool local_align){ // local_align = true ?

  compute_check = 1;

  if (local_align == false) { // Needelman - Wunsch

    int n  = seq_v_.length();
    int m  = seq_h_.length();

    // 1. Initialisierung

    score_matrix [0][0] = 0; // eigentlich überflüssig aber schaden tuts nicht
    tb_matrix [0][0] = 'n';

    for (int i = 0; i <= m; i++){
      score_matrix [0][i]  = (-(i * (-gap)));   // score matrix - gap muss erst positiv gemacht werden, weil es negativ ist
    }

    for (int j = 0; j <= n; j++){
      score_matrix [j][0]  = (-(j * (-gap)));   // score matrix - gap muss erst positiv gemacht werden, weil es negativ ist
    }

    for (int i = 1; i <= m; i++){
      tb_matrix [0][i] = 'h';               // tb_matrix
    }

    for (int j = 1; j <= n; j++){
      tb_matrix [j][0] = 'v';               // tb_matrix
    }


    // 2. compute the rest of the score matrix and the traceback matrix

    for (int j = 1; j <= n; j++){      // for every row
      for (int i = 1; i <= m; i++){    // for every column in a row

        if (seq_v_[j-1] == seq_h_[i-1]) {  // if match        // Achtung Index j-1 and i-1 !!

          score_matrix [j][i] = max(max(score_matrix[j-1][i] + gap, score_matrix[j][i-1] + gap), (score_matrix[j-1][i-1] + match));

          // note: order of the "if statements" plays a role (entries are ambiguos) -> alignments are ambigous
          if (score_matrix[j][i] == (score_matrix[j-1][i-1] + match) ){
              tb_matrix[j][i] = 'd';
            } else if (score_matrix[j][i] == (score_matrix[j-1][i] + gap) ){ // wir zeigen nach oben - gap in seq_h_
              tb_matrix[j][i] = 'v';
            } else if (score_matrix[j][i] == (score_matrix[j][i-1] + gap) ){ // wir zeigen nach links - gap in seq_v
              tb_matrix[j][i] = 'h';
            }

        } else {                                                 // if mismatch     // Achtung Index j-1 and i-1 !!

            score_matrix [j][i] = max(max(score_matrix[j-1][i] + gap, score_matrix[j][i-1] + gap), (score_matrix[j-1][i-1] + mismatch));

            // note: order of the "if statements" plays a role (entries are ambiguos) -> alignments are ambigous
            if (score_matrix[j][i] == (score_matrix[j-1][i-1] + mismatch) ){
              tb_matrix[j][i] = 'd';
            } else if (score_matrix[j][i] == (score_matrix[j-1][i] + gap) ){ // wir zeigen nach links - gap in seq_v
              tb_matrix[j][i] = 'v';
            } else if (score_matrix[j][i] == (score_matrix[j][i-1] + gap) ){ // wir zeigen nach oben - gap in seq_h_
              tb_matrix[j][i] = 'h';
            }

        }
      }
    }

  score = score_matrix[n][m];

   } else {  // Smith Waterman
       cout << "Smith- Waterman wird noch nicht unterstützt" << endl;
  }

}


int getScore() {
  if (compute_check == 1){
      return score;
  } else {
      cout << "compute check failed" << endl;
      return 1;
  }
}


void getAlignment(std::string& a1, std::string& gaps, std::string& a2) {
  std::cout << "a1:   " << a1 << std::endl;
  std::cout << "gaps: " << gaps << std::endl;
  std::cout << "a2:   " << a2 << std::endl;
}
