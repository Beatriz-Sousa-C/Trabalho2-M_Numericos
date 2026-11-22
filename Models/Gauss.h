// Gauss.h - P2: determinante por eliminacao de Gauss.
#ifndef GAUSS_H
#define GAUSS_H

#include "Estruturas.h"

// Pivoteamento parcial, sinal trocado a cada troca de linha, deteccao de matriz singular.
//   A         : matriz (nao e alterada)
//   operacoes : contador de operacoes (SOMAR ao valor recebido)
//   singular  : true se for singular (retorna 0.0)
double detGauss(const Matriz& A, long long& operacoes, bool& singular);

#endif
