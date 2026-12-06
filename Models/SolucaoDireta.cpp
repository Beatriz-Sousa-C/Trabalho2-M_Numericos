#include "SolucaoDireta.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>

namespace {

constexpr double TOLERANCIA_PIVO = 1e-12;

bool dimensoesValidas(const Sistema& sistema, Resultado& resultado) {
    if (sistema.n <= 0 || sistema.C.n != sistema.n ||
        sistema.v.tamanho() != sistema.n) {
        resultado.mensagem = "dimensoes inconsistentes entre n, C e v";
        return false;
    }
    return true;
}

double toleranciaDaMatriz(const Matriz& matriz) {
    double maiorCoeficiente = 0.0;
    for (double valor : matriz.dados) {
        maiorCoeficiente = std::max(maiorCoeficiente, std::fabs(valor));
    }
    return TOLERANCIA_PIVO * maiorCoeficiente;
}

void trocarLinhas(Matriz& matriz, Vetor& vetor, int linhaA, int linhaB) {
    if (linhaA == linhaB) return;
    for (int j = 0; j < matriz.n; ++j) {
        std::swap(matriz(linhaA, j), matriz(linhaB, j));
    }
    std::swap(vetor[linhaA], vetor[linhaB]);
}

int encontrarLinhaPivo(const Matriz& matriz, int coluna) {
    int linhaPivo = coluna;
    for (int i = coluna + 1; i < matriz.n; ++i) {
        if (std::fabs(matriz(i, coluna)) > std::fabs(matriz(linhaPivo, coluna))) {
            linhaPivo = i;
        }
    }
    return linhaPivo;
}

void marcarSingular(Resultado& resultado) {
    resultado.singular = true;
    resultado.detC = 0.0;
    resultado.mensagem = "matriz singular ou numericamente sem pivô adequado";
}

void preencherMetricas(const Sistema& sistema, const Vetor& deslocamentos,
                       Resultado& resultado) {
    resultado.d = deslocamentos;
    resultado.amplitude = Vetor(sistema.n);

    double maiorDeslocamento = 0.0;
    for (int i = 0; i < sistema.n; ++i) {
        resultado.amplitude[i] = sistema.a * resultado.d[i];
        maiorDeslocamento = std::max(maiorDeslocamento, std::fabs(resultado.d[i]));
        resultado.maxAmplitude = std::max(resultado.maxAmplitude,
                                           std::fabs(resultado.amplitude[i]));
    }

    resultado.rompe = resultado.maxAmplitude > LIMITE_AMPLITUDE;
    resultado.aCritico = maiorDeslocamento == 0.0
        ? std::numeric_limits<double>::infinity()
        : LIMITE_AMPLITUDE / maiorDeslocamento;

    double residuoInfinito = 0.0;
    for (int i = 0; i < sistema.n; ++i) {
        double residuoLinha = -sistema.v[i];
        for (int j = 0; j < sistema.n; ++j) {
            residuoLinha += sistema.C(i, j) * resultado.d[j];
        }
        residuoInfinito = std::max(residuoInfinito, std::fabs(residuoLinha));
    }
    resultado.residuo = residuoInfinito;
    resultado.sucesso = true;
}

} // namespace

Resultado resolverGaussDireto(const Sistema& sistema) {
    Resultado resultado;
    resultado.metodo = "Gauss direto";
    if (!dimensoesValidas(sistema, resultado)) return resultado;

    Matriz matriz = sistema.C;
    Vetor ladoDireito = sistema.v;
    const double tolerancia = toleranciaDaMatriz(matriz);
    double determinante = 1.0;

    // Elimina os coeficientes abaixo dos pivôs, aplicando as mesmas
    // operações às linhas do vetor do lado direito.
    for (int k = 0; k < sistema.n; ++k) {
        const int linhaPivo = encontrarLinhaPivo(matriz, k);
        if (std::fabs(matriz(linhaPivo, k)) <= tolerancia) {
            marcarSingular(resultado);
            return resultado;
        }
        if (linhaPivo != k) determinante = -determinante;
        trocarLinhas(matriz, ladoDireito, k, linhaPivo);
        determinante *= matriz(k, k);
        ++resultado.operacoes;

        for (int i = k + 1; i < sistema.n; ++i) {
            const double fator = matriz(i, k) / matriz(k, k);
            ++resultado.operacoes;
            matriz(i, k) = 0.0;
            for (int j = k + 1; j < sistema.n; ++j) {
                matriz(i, j) -= fator * matriz(k, j);
                resultado.operacoes += 2;
            }
            ladoDireito[i] -= fator * ladoDireito[k];
            resultado.operacoes += 2;
        }
    }

    // Substituição regressiva na matriz triangular superior.
    Vetor deslocamentos(sistema.n);
    for (int i = sistema.n - 1; i >= 0; --i) {
        if (std::fabs(matriz(i, i)) <= tolerancia) {
            marcarSingular(resultado);
            return resultado;
        }
        double valor = ladoDireito[i];
        for (int j = i + 1; j < sistema.n; ++j) {
            valor -= matriz(i, j) * deslocamentos[j];
            resultado.operacoes += 2;
        }
        deslocamentos[i] = valor / matriz(i, i);
        ++resultado.operacoes;
    }

    resultado.detC = determinante;
    preencherMetricas(sistema, deslocamentos, resultado);
    return resultado;
}

Resultado resolverGaussJordanDireto(const Sistema& sistema) {
    Resultado resultado;
    resultado.metodo = "Gauss-Jordan direto";
    if (!dimensoesValidas(sistema, resultado)) return resultado;

    Matriz matriz = sistema.C;
    Vetor ladoDireito = sistema.v;
    const double tolerancia = toleranciaDaMatriz(matriz);
    double determinante = 1.0;

    // Normaliza cada linha de pivô e zera a coluna nas demais linhas.
    for (int k = 0; k < sistema.n; ++k) {
        const int linhaPivo = encontrarLinhaPivo(matriz, k);
        if (std::fabs(matriz(linhaPivo, k)) <= tolerancia) {
            marcarSingular(resultado);
            return resultado;
        }
        if (linhaPivo != k) determinante = -determinante;
        trocarLinhas(matriz, ladoDireito, k, linhaPivo);

        const double pivo = matriz(k, k);
        determinante *= pivo;
        ++resultado.operacoes;
        for (int j = k + 1; j < sistema.n; ++j) {
            matriz(k, j) /= pivo;
            ++resultado.operacoes;
        }
        ladoDireito[k] /= pivo;
        ++resultado.operacoes;
        matriz(k, k) = 1.0;

        for (int i = 0; i < sistema.n; ++i) {
            if (i == k) continue;
            const double fator = matriz(i, k);
            for (int j = k + 1; j < sistema.n; ++j) {
                matriz(i, j) -= fator * matriz(k, j);
                resultado.operacoes += 2;
            }
            ladoDireito[i] -= fator * ladoDireito[k];
            resultado.operacoes += 2;
            matriz(i, k) = 0.0;
        }
    }

    resultado.detC = determinante;
    preencherMetricas(sistema, ladoDireito, resultado);
    return resultado;
}
