#include "gauss.h"

// zwraca liczbę bez minusa
double modul( double a)
{
	if(a < 0)
	{
		return -a;
	}
	return a;
}

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
int eliminate(Matrix *mat, Matrix *b){
	
	

	double ile_razy;
	for (int k = 0; k < mat->r-1; k++) {
		// szukamy w kolumnie k największą liczbę (minus nie ma znaczenia)
		int naj = k;
		for( int i = k+1; i<mat->r; i++)
		{
			if(modul(mat->data[i][k]) > modul(mat->data[naj][k]))
			{
				naj = i;
			}
		}

		// zamieniamy wiersz k z wierszem naj, liczba po liczbie
		for( int j = 0; j<mat->c; j++)
		{
			double tmp = mat->data[k][j];
			mat->data[k][j] = mat->data[naj][j];
			mat->data[naj][j] = tmp;
		}

		// w b też trzeba zamienić, bo inaczej wyjdą głupoty
		double tmp_b = b->data[k][0];
		b->data[k][0] = b->data[naj][0];
		b->data[naj][0] = tmp_b;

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

