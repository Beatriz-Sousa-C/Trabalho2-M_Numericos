// _Placeholders.cpp - IMPLEMENTACOES PROVISORIAS para o programa compilar no dia 1.
// >>> APAGUE este arquivo quando P2 (detGauss), P3 (detGaussJordan) e P4 (resolverCramer)
// >>> publicarem as versoes reais. Se mantiver os dois, havera erro de "multiple definition".
#include <cmath>
#include <utility>

#include "InterfaceMetodo.h"

static double detEliminacao(const Matriz& A, long long& ops, bool& singular) {
    Matriz M = A;
    int n = M.n;
    double det = 1.0;
    singular = false;
    for (int k = 0; k < n; ++k) {
        int p = k;
        for (int i = k + 1; i < n; ++i)
            if (std::fabs(M(i, k)) > std::fabs(M(p, k))) p = i;
        if (std::fabs(M(p, k)) < 1e-12) { singular = true; return 0.0; }
        if (p != k) {
            for (int j = 0; j < n; ++j) std::swap(M(p, j), M(k, j));
            det = -det;
        }
        det *= M(k, k);
        ++ops;
        for (int i = k + 1; i < n; ++i) {
            double m = M(i, k) / M(k, k);
            ++ops;
            for (int j = k; j < n; ++j) { M(i, j) -= m * M(k, j); ops += 2; }
        }
    }
    return det;
}

double detGauss(const Matriz& A, long long& operacoes, bool& singular) {
    return detEliminacao(A, operacoes, singular);
}

double detGaussJordan(const Matriz& A, long long& operacoes, bool& singular) {
    return detEliminacao(A, operacoes, singular);
}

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
