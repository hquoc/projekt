#include "gauss.h"

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
	
	double ile_razy;
	for (int k = 0; k < mat->r-1; k++) {
		
		for (int i = k+1; i < mat->r; i++) {
			if (mat->data[k][k] == 0) {
				return 1;
			}
			ile_razy = mat->data[i][k] / mat->data[k][k];
		
			for (int j = 0; j < mat->c; j++) {
			mat->data[i][j] -= mat->data[k][j]*ile_razy;
			}
			
			b->data[i][0] -= b->data[k][0]*ile_razy; 
		}
	}		
	
	return 0;
}

