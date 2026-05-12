


 // for (int j = 0; j <= n; j++){
   //   if (maximum < *max_element(score_matrix[j].begin(), score_matrix[j].end())) {      // wofür * ? // besser machen
   //     maximum  =  *max_element(score_matrix[j].begin(), score_matrix[j].end());
    //  }
   // }

/*    Note
  gibt es irgendwelche Randfälle??
  siehe Test.cpp Initialiseriung; wie gehe ich mit gap <0 und >0 um
  sind gap und mismtach kosten in der Eingabe immer negativ??? YES
  kann man dieses Programm auch mit anderen Programmen aufrufen oder nur für spielereien mit der Kommando Zeile?

*/


// note zu local alignment
// andere score Matrix (nur Inititalisierung?) - check
// tb matrix same
// anderer score (how to find max and score_matrix[j][i])
// anderer traceback
// note: Ergebnis nicht eindeutig // Suche des Maximums




/*

   // output the score matrix
    for (int j = 0; j <= n ; j++){
      for (int i = 0; i <= m; i++){
        cout << score_matrix[j][i];
        if (score_matrix[j][i] < 0) {
          cout << "  ";
        } else {
          cout << "   ";
        }
    }
    cout << endl << endl;}

   // output the tb matrix
    for (int j = 0; j <= n ; j++){
      for (int i = 0; i <= m; i++){
        cout << tb_matrix[j][i] << "   ";
    }
    cout << endl << endl; }


*/



/*

void compute

std::string Alignment::getSequence_h() {
    return Alignment::seq_h_;
}

std::string Alignment::getSequence_v() {
    return Alignment::seq_v_;
}

//  const std::string seq_h = Alignment::getSequence_h();
//  const std::string seq_v = Alignment::getSequence_v();



//  std::string a1{};      // seq_v_
//  std::string a2{};      // seq_h_
//  std::string gaps{};    // | bei match

// ....

//  Alignment::a1_ = a1;
//  Alignment::a2_ = a2;
//  Alignment::gaps_ = gaps;




Member

//  Alignment::score_rows(m + 1, 0);
//  Alignment::score_matrix(n + 1, score_rows);

//  Alignment::tb_rows(m + 1, 'n');
//  Alignment::tb_matrix(n + 1, tb_rows);


*/

// was sind die gaps: so wie hits in Aufgabe1
// ist ein Vektor mit Positionen der "gaps"
// aber wo kommen die gaps her?




/*
   for (int i = 1; i <= m; i++){
     tb_matrix [0][i] = 'n';               // tb_matrix
   }

   for (int j = 1; j <= n; j++){
     tb_matrix [j][0] = 'n';               // tb_matrix
   }

*/

/*

// seq_h_.clear();
// seq_v_-clear();

enum class Traceback {DIAGONAL, HORIZONTAL, VERTICAL, NONE};
const char NONE = 'n';
const char DIAGONAL = 'd';
const char HORIZONTAL = 'h';
const char VERTICAL = 'v';

// std::vector<Traceback> traceback{};
// std::vector<char> traceback{};
// std::vector<int> gap_positions{};

//std::string getSequence_h();
//std::string getSequence_v();

*/
