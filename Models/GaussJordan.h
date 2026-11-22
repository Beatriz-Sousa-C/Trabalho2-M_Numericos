// GaussJordan.h - P3: determinante por Gauss-Jordan.
#ifndef GAUSSJORDAN_H
#define GAUSSJORDAN_H

#include "Estruturas.h"

// MESMA interface e mesmas regras de detGauss (P2): nao altera A, SOMA em 'operacoes',
// sinaliza 'singular'. Assim a comparacao entre os dois metodos e justa.
double detGaussJordan(const Matriz& A, long long& operacoes, bool& singular);

#endif
