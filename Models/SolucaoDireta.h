#ifndef SOLUCAO_DIRETA_H
#define SOLUCAO_DIRETA_H

#include "Estruturas.h"

// Resolve C*d=v diretamente, sem calcular determinantes.
Resultado resolverGaussDireto(const Sistema& sistema);
Resultado resolverGaussJordanDireto(const Sistema& sistema);

#endif // SOLUCAO_DIRETA_H
