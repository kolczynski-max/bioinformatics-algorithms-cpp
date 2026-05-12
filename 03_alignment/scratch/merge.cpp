

// traceback

 bool condition = true;
 int i = 0; // column
 int j = 0; // row

  if (local_align == false){

    int i = m;
    int j = n;

    condition = (i > 0 || j > 0);

  } else {

      // starting position of the traceback
    for (int k = 0; k <= n; k ++){
      for (int l = 0; l <= m; l++){
        if (score_matrix[k][l] == max){
          j = k;
          i = l;
          break;  // optional aber macht programm schneller
        }
      }
    }

    condition = (score_matrix[j][i] != 0);
  }


  while (condition){
    if(tb_matrix[j][i] == 'd'){
      a1_.push_back(seq_v_[j-1]);               // push.back character des Strings
      a2_.push_back(seq_h_[i-1]);               // push.back character des Strings
      if (Alignment::seq_v_[j-1] == Alignment::seq_h_[i-1]){
          gaps_.push_back('|');         // push.back "|"
      } else {
          gaps_.push_back(' ');        // push.back " "
      }
      i--;
      j--;
      if (local_align == false) {
        condition = (i > 0 || j > 0);
      } else {
        condition = (score_matrix[j][i] != 0);
      }
    }

    else if (tb_matrix[j][i] == 'h'){
      a1_.push_back('-');
      a2_.push_back(seq_h_[i-1]);
      gaps_.push_back(' ');
      i--;
      if (local_align == false) {
        condition = (i > 0 || j > 0);
      } else {
        condition = (score_matrix[j][i] != 0);
      }
    }
    else if (tb_matrix[j][i] == 'v'){
      a1_.push_back(seq_v_[j-1]);
      a2_.push_back('-');
      gaps_.push_back(' ');
      j--;
      if (local_align == false) {
        condition = (i > 0 || j > 0);
      } else {
        condition = (score_matrix[j][i] != 0);
      }
    }
  }


} // compute end
