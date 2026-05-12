#include "BLAST_Neighborhood.hpp"
// #include <omp.h> 

// paar funktionalitäten auslagern
std::vector<NHResult> BLAST_Neighborhood::generateNeighborhood (const std::string& query, 
                                                                const ScoreMatrix& matrix,
                                                                const int word_size, 
                                                                const int score_threshold,
                                                                const int threads){    

    // Randfälle 
    if(threads != 1){
        throw std::invalid_argument("die Anzahl der Threads muss eins sein");        
    }
    if(query.length() < word_size || word_size < 1){
        std::vector<NHResult> BLAST_NH_empty;  
        return BLAST_NH_empty;  
    }

    const uint32_t infix_number = query.length() - word_size + 1; 
    std::vector<NHResult> BLAST_NH (infix_number);  
    std::string infix{};

    std::vector<int> safed_sigma, current_score, max_rest_score;        		           // help data structures        
    std::vector<char> versuch;           
    int pos = 0; 
  
    // for each Infix calculate the Neighbourhood   - openmp 
    for (int i = 0; i < infix_number; i++){                                              // Anzahl der Infixe = query.length() - word_size + 1
        infix = query.substr(i, word_size); 
        BLAST_NH[i].infix = infix;                                        		          // push into BLAST_NH[i].infix
       
        // Initialize help data structures 
        safed_sigma.assign (word_size, 0); 
        current_score.assign (word_size, 0); 
        max_rest_score.assign (word_size + 1, 0);    
        for (int x = word_size - 1; x >= 0; x--) {
            max_rest_score[x] = max_rest_score[x+1] + matrix.ScoreMatrix::score(infix[x], infix[x]);
        }
        versuch.assign (word_size, '!'); 
        
        // Calculate the neighbors for an infix
        pos = 0;  

        while (!(safed_sigma[0] == 20)){        						                     // go through all (relevant) permutations. sprich, wenn das erste Element von safed_sigma_pos == 20 ist!   
            
            if (safed_sigma[pos] == 20){ 					                                 // wenn wir an einer position alle AS durchpribiert haben -> vorgänger Position erhöhen und diese Position betrachten
                safed_sigma[pos] = 0;          					                        	 // reset safed_sigma[pos]
                ++safed_sigma[pos-1];        	 			                	             // safed_sigma wird erhöht, wenn wir von allen nachfolgen Postionen alle Kombinationen durchpribiert haben 
                pos --;                                                                      // pos ist hier in jedem Fall > 0 
            }else{

                // Update current_score
                if(pos == 0){
                    current_score[pos] = matrix.ScoreMatrix::score(infix[pos],  TranslationTableAminoAcids::INT_TO_CHAR[safed_sigma[pos]]);                       
                }else{
                    current_score[pos] = matrix.ScoreMatrix::score(infix[pos],  TranslationTableAminoAcids::INT_TO_CHAR[safed_sigma[pos]]) + current_score[pos-1];  
                }  

                if(current_score[pos] + max_rest_score[pos+1] >= score_threshold){                           // ist current_score der derzeitigen teilpermutation noch machbar -> Char aus Sigma eligible        
                    versuch[pos] =  TranslationTableAminoAcids::INT_TO_CHAR[safed_sigma[pos]];                                 // versuch[pos] befüllen  -> hat segmentation fault verursacht  //  alternative versuch.push_back(Sigma[safed_sigma[pos]]); 
                    if(versuch[word_size-1] == '!'){                                                     // Das Update von Versuch erfolgte nicht an letzter Stelle! -> Versuch noch nicht voll!
                        pos ++;                                                                           // nächste infix position     
                    } 
                    else{                                                                              // Der Update von Versuch erfolgte an letzter Stelle! -> Versuch ist voll! -> wir sind an letzter Position!  pos == word_size -1  / Lösung ausgeben // wir sind an der letzten position
                        std::string Nachbar(versuch.begin(), versuch.end());                           // string Nachbar aus vector versuch generieren                     //  alt. for (int w = 0; w < word_size; w++) Nachbar.push_back(versuch[w]);  
                        BLAST_NH[i].neighbors.push_back({Nachbar ,current_score[pos]}); 
                        versuch[pos] = '!';                                                            // versuch letzen eintrag markieren  -  '!' wird immer nur am letzten Eintrag stehen // immer wenn wir was gefunden haben direkt wieder '!' an die letzt Position 
                        safed_sigma[pos] ++;                                                           // auch wenn wir erfolgreich waren, müssen wir weiter machen   // wir bleiben solange an der letzten position bis safed_sigma == 20
                    } 
                }else{  
                    safed_sigma[pos]++;           					                                    // update: safed_sigma_pos[pos] ++;      - wie weit sind wir an dieser pos schon in Sigma gekommen wird um eins erhöht    // wenn wir nicht erfplgreich waren, müssen wir weiter machen
                } 
            }
        }    
    }   
    return BLAST_NH;
}