#include "backsubst.h"

/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int backsubst( Matrix *x, Matrix *mat, Matrix *b)
{
  int n = mat->r; // ile mamy równań

  if(mat->c != n || b->r != n || x->r != n) // rozmiary się nie zgadzają
  {
    return 2;
  }

  // idziemy od dołu, bo w ostatnim wierszu jest tylko jedna niewiadoma
  for( int i = n-1; i>=0; i--)
  {
    double suma = 0;

    if(mat->data[i][i] == 0) // przez 0 nie dzielimy
    {
      return 1;
    }

    // zbieramy to co już policzone na prawo od przekątna
    for( int j = i+1; j<n; j++)
    {
      suma += mat->data[i][j] * x->data[j][0];
    }
    x->data[i][0] = (b->data[i][0] - suma) / mat->data[i][i]; // jak na algebrze, przenosimy i dzielimy
  }

  return 0;
}
