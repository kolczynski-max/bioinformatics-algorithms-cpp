
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main (){

  int match    =   3;
  int mismatch =   -4;
  int gap      =   -1;

  string seq_v_ = "MYMISSISAHIPPIE";
  string seq_h_ = "IMISSMISSISSIPPI";

  const int n  = seq_v_.length();
  const int m  = seq_h_.length();

  cout << endl << n << endl;
  cout << endl << m << endl;

  int score = 0;

  // create score_matrix
  std::vector<int> score_rows(m+1, 0);
  std::vector<std::vector<int>> score_matrix(n+1, score_rows);

  // create traceback matrix
  std::vector<char> tb_rows(m+1, 'n');
  std::vector<std::vector<char>> tb_matrix(n+1, tb_rows);

   // 1. Initialisierung
   score_matrix [0][0] = 0; // eigentlich überflüssig aber schaden tuts nicht
   tb_matrix [0][0] = 'n';

   for (int i = 0; i <= m; i++){
     score_matrix [0][i]  = 0;   // score matrix - gap muss erst positiv gemacht werden, weil es negativ ist
   }

   for (int j = 0; j <= n; j++){
     score_matrix [j][0]  = 0;   // score matrix - gap muss erst positiv gemacht werden, weil es negativ ist
   }

   for (int i = 1; i <= m; i++){
     tb_matrix [0][i] = 'n';               // tb_matrix
   }

   for (int j = 1; j <= n; j++){
     tb_matrix [j][0] = 'n';               // tb_matrix
   }


   // 2. Compute the rest of the score-matrix and the traceback-matrix
   int s;

   for (int j = 1; j <= n; j++){      // for every row
     for (int i = 1; i <= m; i++){    // for every column in a row

    // if match  // Achtung Index j-1 and i-1 !!
      if (seq_v_[j-1] == seq_h_[i-1]) {
         s = match;
       } else {
         s = mismatch;
       }

       score_matrix [j][i] = max(max(max(score_matrix[j-1][i] + gap, score_matrix[j][i-1] + gap), (score_matrix[j-1][i-1] + s)), 0);
       //score_matrix [j][i] = max(max(max(score_matrix[j-1][i] + gap, score_matrix[j][i-1] + gap), (score_matrix[j-1][i-1] + s)), 0);

       if      (score_matrix[j][i] == (score_matrix[j-1][i-1] + s))  {tb_matrix[j][i] = 'd';}
       else if (score_matrix[j][i] == (score_matrix[j-1][i] + gap))  {tb_matrix[j][i] = 'v';} // wir zeigen nach oben - gap in seq_h
       else if (score_matrix[j][i] == (score_matrix[j][i-1] + gap))  {tb_matrix[j][i] = 'h';} // wir zeigen nach links - gap in seq_v
       else if (score_matrix[j][i] == 0)                             {tb_matrix[j][i] = 'n';}
         // note: order of the "if statements" plays a role (entries are ambiguos) -> alignments are ambigous

       }
     }


   cout << endl << score << endl << endl;

    // output the score matrix
     for (int j = 0; j <= n ; j++){
       for (int i = 0; i <= m; i++){
         cout << score_matrix[j][i];
         if (score_matrix[j][i] < 10) {
           cout << "   ";
         } else {
           cout << "  ";
         }
     }
     cout << endl; }

     cout << endl;

    // output the tb matrix
     for (int j = 0; j <= n ; j++){
       for (int i = 0; i <= m; i++){
         cout << tb_matrix[j][i] << "   ";
     }
     cout << endl; }



    int max = 0;
    for (int j = 0; j <= n; j++){
      if (max < *max_element(score_matrix[j].begin(), score_matrix[j].end())){
        max =  *max_element(score_matrix[j].begin(), score_matrix[j].end());
      }
    }
    score = max;

    cout << score << endl;

 int k = 0;
 int l = 0;
 for (int j = 0; j <= n; j ++){
   for (int i = 0; i <= m; i++){
     if (score_matrix[j][i] == max){
       k = j;
       l = i;
       }
     }
   }


cout << k << endl; // row
cout << l << endl; // column
cout << score_matrix [k][l] << endl;


  std::string a1{};      // seq_v_
  std::string a2{};      // seq_h_
  std::string gaps{};    // | bei match

  int i = l;
  int j = k;

     while (score_matrix[j][i] != 0){ //
       if(tb_matrix[j][i] == 'd'){
         a1.push_back(seq_v_[j-1]);               // push.back character des Strings
         a2.push_back(seq_h_[i-1]);               // push.back character des Strings
         if (seq_v_[j-1] == seq_h_[i-1]){
             gaps.push_back('|');         // push.back "|"
         } else {
             gaps.push_back(' ');        // push.back " "
         }
         i--;
         j--;
       }
       else if (tb_matrix[j][i] == 'h'){
         a1.push_back('-');               //
         a2.push_back(seq_h_[i-1]);               //
         if (seq_v_[j-1] == seq_h_[i-1]){
             gaps.push_back('|');         // push.back "|"
         } else {
             gaps.push_back(' ');         // push.back " "
         }
         i--;
       }
       else if (tb_matrix[j][i] == 'v'){
         a1.push_back(seq_v_[j-1]);               //
         a2.push_back('-');                      //
         if (seq_v_[j-1] == seq_h_[i-1]){
             gaps.push_back('|');         // push.back "|"
         } else {
             gaps.push_back(' ');         // push.back " "
         }
         j--;
       }
    }

     reverse(a1.begin(), a1.end());
     reverse(a2.begin(), a2.end());
     reverse(gaps.begin(), gaps.end());

     std::cout << "a1:    " << a1 << std::endl;
     std::cout << "gaps:  " << gaps << std::endl;
     std::cout << "a2:    " << a2 << std::endl;
     std::cout << "score: " << score << std::endl;

 return 0;

}
