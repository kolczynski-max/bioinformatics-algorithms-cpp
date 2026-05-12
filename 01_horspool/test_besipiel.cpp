#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <iostream>

int main (){

  std::string test_pattern = "abcdefefaabedde";
  int m = test_pattern.length();
  std::cout << m << '\n';

  std::map<char, int> lookup;

  for (int i = 0;  i <= m; i++){
    lookup[test_pattern[i]] = m;
    // std::cout << lookup[test_pattern[i]] << '\n';
  }
  for (int j = 0; j < m; j ++){
   lookup[test_pattern[j]] = m - j;
  }
   // bspl testläufe
  std::cout << lookup['a'] <<'\n';
  std::cout << lookup['e'] <<'\n';

}
