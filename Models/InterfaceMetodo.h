// InterfaceMetodo.h - contrato entre os papeis.
// Reune os headers dos tres metodos. Cada funcao fica no seu proprio par .h/.cpp:
//   detGauss        -> Gauss.h / Gauss.cpp               (P2)
//   detGaussJordan  -> GaussJordan.h / GaussJordan.cpp   (P3)
//   resolverCramer  -> Cramer.h / Cramer.cpp             (P4)
//   resolvers diretos -> SolucaoDireta.h / .cpp (sem regra de Cramer)
// Regras comuns aos dois determinantes (tipo FuncaoDet, em Cramer.h):
//   - recebem a matriz sem altera-la (trabalham em copia);
//   - SOMAM ao contador 'operacoes' (nao o zeram);
//   - sinalizam matriz singular em 'singular' e retornam 0.0.
#ifndef INTERFACEMETODO_H
#define INTERFACEMETODO_H

#include "Estruturas.h"
#include "Gauss.h"
#include "GaussJordan.h"
#include "Cramer.h"
#include "SolucaoDireta.h"

#endif
