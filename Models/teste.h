// teste.h - P5: casos de teste, referencia independente e gravacao de resultados.csv
#ifndef TESTE_H
#define TESTE_H

#include <string>
#include <vector>

#include "Estruturas.h"

// Um caso de teste: um sistema C d = v e, quando existir, a solucao exata conhecida
struct CasoTeste {
    std::string nome;        // identificador curto (vai para a coluna "caso" do CSV)
    std::string descricao;   // o que o caso testa
    Sistema s;
    bool temExata = false;   // true quando d foi escolhido antes e v = C * d
    Vetor dExata;
};

// Monta a lista de casos: padrao do enunciado, variacoes de C e de v, ruptura,
// singular, mal condicionado e sistemas aleatorios (semente fixa, reprodutivel)
std::vector<CasoTeste> gerarCasos();

// Referencia INDEPENDENTE: resolve C d = v por eliminacao com pivoteamento parcial
// na matriz aumentada, em long double, sem usar detGauss, detGaussJordan nem Cramer
// Retorna false se a matriz for (numericamente) singular
bool resolverReferencia(const Sistema& s, Vetor& d);

// Roda Cramer + Gauss e Cramer + Gauss-Jordan em todos os casos, confere com a
// referencia, imprime um resumo na tela e grava o CSV. Retorna true se gravou
bool executarLote(const std::string& caminhoCSV = "resultados.csv");

#endif