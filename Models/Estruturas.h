// Estruturas.h - Tipos de dados compartilhados por todas as divisões
// Tema 3: amplitudes de pendulos a*d, com C d = v resolvido pela regra de Cramer.
#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#include <string>
#include <vector>

#include "constantes.h"

// Vetor de n posicoes (acesso por v[i], i = 0..n-1).
struct Vetor {
    std::vector<double> x;
    Vetor() {}
    explicit Vetor(int n) : x(n, 0.0) {}
    int tamanho() const { return static_cast<int>(x.size()); }
    double& operator[](int i) { return x[i]; }
    const double& operator[](int i) const { return x[i]; }
};

// Matriz quadrada n x n guardada em um unico vetor (acesso por M(i, j)).
struct Matriz {
    int n;
    std::vector<double> dados;
    Matriz() : n(0) {}
    explicit Matriz(int n_) : n(n_), dados(static_cast<size_t>(n_) * n_, 0.0) {}
    double& operator()(int i, int j) { return dados[static_cast<size_t>(i) * n + j]; }
    const double& operator()(int i, int j) const { return dados[static_cast<size_t>(i) * n + j]; }
};

// Dados de entrada do problema: n, parametro a, matriz C e vetor v.
struct Sistema {
    int n;
    double a;
    Matriz C;
    Vetor v;
    Sistema() : n(0), a(1.0) {}
};

// Saida de um metodo (preenchida por P4; consumida por P5 e P6).
struct Resultado {
    std::string metodo;          // ex.: "Cramer + Gauss"
    bool sucesso = false;        // false se C for singular ou houver erro
    bool singular = false;       // det(C) == 0 (ou numericamente nulo)
    std::string mensagem;        // explicacao quando sucesso == false
    double detC = 0.0;           // determinante de C
    Vetor d;                     // deslocamentos d_i = det(C_i)/det(C)
    Vetor amplitude;             // a * d_i
    double maxAmplitude = 0.0;   // max |a*d_i|
    double aCritico = 0.0;       // 3 / max|d_i|; infinito se todos os d_i forem 0
    bool rompe = false;          // true se alguma |a*d_i| > LIMITE_AMPLITUDE
    double residuo = 0.0;        // norma infinito de (C d - v)
    long long operacoes = 0;     // contador de operacoes aritmeticas
};

#endif
