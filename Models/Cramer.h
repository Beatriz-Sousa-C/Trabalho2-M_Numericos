// Cramer.h - P4: regra de Cramer e criterio de ruptura.
#ifndef CRAMER_H
#define CRAMER_H

#include <string>
#include "Estruturas.h"

// Tipo comum aos dois metodos de determinante (detGauss e detGaussJordan).
typedef double (*FuncaoDet)(const Matriz& A, long long& operacoes, bool& singular);

// d_i = det(C_i)/det(C), amplitude a*d_i, residuo ||C d - v|| e criterio de ruptura
// (|a*d_i| > LIMITE_AMPLITUDE). Usa 'det' para todos os determinantes.
Resultado resolverCramer(const Sistema& s, FuncaoDet det, const std::string& nomeMetodo);

#endif
