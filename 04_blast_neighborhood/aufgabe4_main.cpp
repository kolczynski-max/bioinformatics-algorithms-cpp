
#include "BLAST_Neighborhood.hpp"
#include "a4_util.h"
//#include <omp.h> 

int main (int argc, const char* argv[]){

	if (!(argc == 6)){
		std::cout << '\n' << "error: invalid Input, must enter five argumets" << '\n\n';
		return 1;
 	} 

	BLAST_Neighborhood Nachbarn; 
	
	const std::string query = argv[1]; 
	ScoreMatrix sc_matrix; 
	sc_matrix.ScoreMatrix::load(argv[2]); 
	const int word_size = atoi(argv[3]); 
	const int score_threshold = atoi(argv[4]) ; 
	const int threads = atoi(argv[5]); 

	// double start = omp_get_wtime();

	std::vector<NHResult> NH_table = Nachbarn.generateNeighborhood(query, sc_matrix, word_size, score_threshold, threads);  // brauchen wir eine Instanz der Klasse UND einen Ausgabe Vector?

	// double end = omp_get_wtime();
	// double time = end - start; 

	int n = (query.length() - word_size) + 1;

	// for every Infix 
	for (int i = 0; i < n; i++ ){

		std::cout << NH_table[i].infix << ": "; 

		int k = NH_table[i].neighbors.size(); // k ist anzahl der Neighbours, muss zur Variable werden 

		// for every neighbor of an infix
		for (int j = 0;  j < k; j++){
			std::cout << " (" << NH_table[i].neighbors[j].first << ", " << NH_table[i].neighbors[j].second << ')'; 
		}
		std::cout << '\n';
	}

	// std::cout << "time: " << time << "s" << '\n';  
	return 0; 
	

}
