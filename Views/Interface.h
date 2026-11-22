// Interface.h - Leitura (teclado/arquivo), validacao, impressao e menu. (P1)
#ifndef INTERFACE_H
#define INTERFACE_H

#include <string>
#include "Estruturas.h"

// Sistema padrao de calibracao do enunciado: a = 1, C = [1 1 10; 1 10 1; 10 1 1], v = {12,12,12}.
Sistema sistemaPadrao();

// Leitura. Retornam false e preenchem 'erro' quando algo estiver errado.
bool lerTeclado(Sistema& s, std::string& erro);
bool lerArquivo(const std::string& caminho, Sistema& s, std::string& erro);

// Validacao: n em [1, N_MAX], a > 0, dimensoes coerentes, nenhum valor NaN/inf.
bool validarSistema(const Sistema& s, std::string& erro);

// Impressao.
void imprimirSistema(const Sistema& s);
void imprimirResultado(const Resultado& r, const Sistema& s);
void imprimirComparacao(const Resultado& gauss, const Resultado& jordan);

// Executa os dois metodos sobre o sistema e imprime tudo (usado pelo menu e pelo modo arquivo).
void executarAmbos(const Sistema& s);

// Laco do menu interativo.
void executarMenu();

#endif
