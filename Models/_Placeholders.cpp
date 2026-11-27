// _Placeholders.cpp - IMPLEMENTACOES PROVISORIAS para o programa compilar no dia 1.
// >>> APAGUE este arquivo quando P2 (detGauss), P3 (detGaussJordan) e P4 (resolverCramer)
// >>> publicarem as versoes reais. Se mantiver os dois, havera erro de "multiple definition".
// detGauss (P2) e detGaussJordan (P3) ja foram publicados; resta so resolverCramer (P4).
#include <cmath>

#include "InterfaceMetodo.h"

Resultado resolverCramer(const Sistema& s, FuncaoDet det, const std::string& nomeMetodo) {
    Resultado r;
    r.metodo = nomeMetodo;
    bool sing = false;
    r.detC = det(s.C, r.operacoes, sing);
    if (sing) {
        r.singular = true;
        r.mensagem = "Matriz C singular (det = 0): a regra de Cramer nao se aplica.";
        return r;
    }
    int n = s.n;
    r.d = Vetor(n);
    r.amplitude = Vetor(n);
    for (int i = 0; i < n; ++i) {
        Matriz Ci = s.C;
        for (int k = 0; k < n; ++k) Ci(k, i) = s.v[k];
        bool si = false;
        r.d[i] = det(Ci, r.operacoes, si) / r.detC;
        ++r.operacoes;
        r.amplitude[i] = s.a * r.d[i];
        r.maxAmplitude = std::fmax(r.maxAmplitude, std::fabs(r.amplitude[i]));
        if (std::fabs(r.amplitude[i]) > LIMITE_AMPLITUDE) r.rompe = true;
    }
    for (int i = 0; i < n; ++i) {
        double soma = 0.0;
        for (int j = 0; j < n; ++j) soma += s.C(i, j) * r.d[j];
        r.residuo = std::fmax(r.residuo, std::fabs(soma - s.v[i]));
    }
    r.sucesso = true;
    return r;
}
