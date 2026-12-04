// tests_gauss_jordan.cpp - P3: testes unitarios de detGaussJordan.
// Programa SEPARADO (tem seu proprio main): NAO inclua no Makefile do programa principal.
// Compilar e rodar (a partir da raiz do projeto):
//   g++ -std=c++17 -Wall -Wextra -IModels -o test_gj tests/tests_gauss_jordan.cpp Models/GaussJordan.cpp Models/Gauss.cpp && ./test_gj
// (Gauss.cpp entra so para a secao [7], que compara os dois metodos.)
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "Gauss.h"
#include "GaussJordan.h"

static int total = 0, falhas = 0;

static void verifica(bool ok, const char* nome) {
    ++total;
    if (!ok) { ++falhas; std::printf("  FALHOU: %s\n", nome); }
    else std::printf("  ok:     %s\n", nome);
}

static bool perto(double a, double b, double tolRel = 1e-9) {
    return std::fabs(a - b) <= tolRel * std::fmax(1.0, std::fmax(std::fabs(a), std::fabs(b)));
}

static Matriz fazer(int n, const std::vector<double>& v) {
    Matriz M(n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) M(i, j) = v[static_cast<size_t>(i) * n + j];
    return M;
}

// Referencia independente: expansao de Laplace pela primeira linha (so para n pequeno).
static double detLaplace(const Matriz& A) {
    int n = A.n;
    if (n == 1) return A(0, 0);
    double det = 0.0;
    for (int c = 0; c < n; ++c) {
        Matriz S(n - 1);
        for (int i = 1; i < n; ++i) {
            int jj = 0;
            for (int j = 0; j < n; ++j) {
                if (j == c) continue;
                S(i - 1, jj++) = A(i, j);
            }
        }
        det += ((c % 2 == 0) ? 1.0 : -1.0) * A(0, c) * detLaplace(S);
    }
    return det;
}

int main() {
    long long ops;
    bool sing;

    std::printf("[1] Valores conhecidos\n");
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {10, 1, 1, 1, 10, 1, 1, 1, 10}), ops, sing);
        verifica(!sing && perto(d, 972.0), "matriz do enunciado [10 1 1; 1 10 1; 1 1 10]: det = 972");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {1, 1, 10, 1, 10, 1, 10, 1, 1}), ops, sing);
        verifica(!sing && perto(d, -972.0), "mesma matriz com linhas invertidas: det = -972");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {1, 0, 0, 0, 1, 0, 0, 0, 1}), ops, sing);
        verifica(!sing && perto(d, 1.0), "identidade 3x3: det = 1");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {2, -1, 0, -1, 2, -1, 0, -1, 2}), ops, sing);
        verifica(!sing && perto(d, 4.0), "tridiagonal 3x3: det = 4");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(1, {7.5}), ops, sing);
        verifica(!sing && perto(d, 7.5), "1x1: det = 7.5");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(2, {3, 8, 4, 6}), ops, sing);
        verifica(!sing && perto(d, -14.0), "2x2: 3*6 - 8*4 = -14");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {2, 0, 0, 0, -3, 0, 0, 0, 0.5}), ops, sing);
        verifica(!sing && perto(d, -3.0), "diagonal 3x3: 2 * -3 * 0.5 = -3");
    }

    std::printf("[2] Sinal das trocas de linha\n");
    {
        ops = 0;
        double d = detGaussJordan(fazer(2, {0, 1, 1, 0}), ops, sing);
        verifica(!sing && perto(d, -1.0), "pivo zero na posicao (0,0): det = -1");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {0, 0, 1, 0, 1, 0, 1, 0, 0}), ops, sing);
        verifica(!sing && perto(d, -1.0), "permutacao com 1 troca: det = -1");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {0, 1, 0, 0, 0, 1, 1, 0, 0}), ops, sing);
        verifica(!sing && perto(d, 1.0), "permutacao ciclica (2 trocas): det = +1");
    }

    std::printf("[3] Matrizes singulares\n");
    {
        ops = 0;
        double d = detGaussJordan(fazer(2, {1, 2, 2, 4}), ops, sing);
        verifica(sing && d == 0.0, "2x2 linhas proporcionais");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {1, 2, 3, 4, 5, 6, 7, 8, 9}), ops, sing);
        verifica(sing && d == 0.0, "3x3 [1..9]: posto 2");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {1, 2, 3, 4, 5, 6, 5, 7, 9}), ops, sing);
        verifica(sing && d == 0.0, "exemplos/singular.txt: linha 3 = linha 1 + linha 2");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {0, 0, 0, 0, 0, 0, 0, 0, 0}), ops, sing);
        verifica(sing && d == 0.0, "matriz nula");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {1, 2, 3, 0, 0, 0, 4, 5, 6}), ops, sing);
        verifica(sing && d == 0.0, "linha de zeros");
    }
    {
        ops = 0;
        double d = detGaussJordan(fazer(3, {1, 2, 1, 2, 4, 2, 3, 1, 5}), ops, sing);
        verifica(sing && d == 0.0, "linha 2 = 2 * linha 1 (dependencia so aparece no 2o pivo)");
    }
    {
        // Matriz pequena mas NAO singular: a tolerancia e relativa, nao absoluta.
        ops = 0;
        double d = detGaussJordan(fazer(2, {1e-9, 0, 0, 1e-9}), ops, sing);
        verifica(!sing && perto(d, 1e-18, 1e-6), "matriz com escala 1e-9 nao e marcada como singular");
    }

    std::printf("[4] Comparacao com referencia independente (Laplace)\n");
    {
        std::srand(12345);
        bool todos = true;
        for (int n = 2; n <= 7; ++n) {
            for (int rep = 0; rep < 20; ++rep) {
                Matriz M(n);
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) M(i, j) = (std::rand() % 2001 - 1000) / 100.0;
                ops = 0;
                double dj = detGaussJordan(M, ops, sing);
                double dl = detLaplace(M);
                if (sing || !perto(dj, dl, 1e-8)) {
                    todos = false;
                    std::printf("    divergencia n=%d rep=%d: gauss-jordan=%.12g laplace=%.12g\n", n, rep, dj, dl);
                }
            }
        }
        verifica(todos, "120 matrizes aleatorias (n = 2..7)");
    }

    std::printf("[5] Contrato da interface\n");
    {
        Matriz M = fazer(3, {10, 1, 1, 1, 10, 1, 1, 1, 10});
        Matriz copia = M;
        ops = 0;
        detGaussJordan(M, ops, sing);
        verifica(M.dados == copia.dados, "A nao e alterada");
    }
    {
        Matriz M = fazer(3, {10, 1, 1, 1, 10, 1, 1, 1, 10});
        ops = 0;
        detGaussJordan(M, ops, sing);
        long long uma = ops;
        detGaussJordan(M, ops, sing);
        verifica(uma > 0 && ops == 2 * uma, "operacoes sao SOMADAS, nao zeradas");
    }
    {
        Matriz M = fazer(3, {10, 1, 1, 1, 10, 1, 1, 1, 10});
        ops = 100;
        sing = true;  // valor "sujo": a funcao deve reescrever
        detGaussJordan(M, ops, sing);
        verifica(!sing && ops > 100, "singular e reescrito a cada chamada");
    }
    {
        Matriz vazia;
        ops = 0;
        double d = detGaussJordan(vazia, ops, sing);
        verifica(!sing && d == 1.0 && ops == 0, "matriz 0x0: det = 1 (mesmo comportamento de detGauss)");
    }

    std::printf("[6] Contagem de operacoes (convencao documentada em GaussJordan.cpp)\n");
    {
        // Sem singularidade: soma_{k=0}^{n-1} [1 + r + 2r(n-1)], com r = n-1-k
        bool ok = true;
        for (int n = 1; n <= 8; ++n) {
            Matriz M(n);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) M(i, j) = (i == j) ? n + 1.0 : 1.0 / (1 + i + j);
            long long esperado = 0;
            for (int k = 0; k < n; ++k) {
                long long r = n - 1 - k;
                esperado += 1 + r + 2 * r * (n - 1);
            }
            ops = 0;
            detGaussJordan(M, ops, sing);
            if (ops != esperado) {
                ok = false;
                std::printf("    n=%d: contado=%lld esperado=%lld\n", n, ops, esperado);
            }
        }
        verifica(ok, "contagem bate com a formula (n = 1..8)");
    }
    {
        ops = 0;
        detGaussJordan(fazer(3, {10, 1, 1, 1, 10, 1, 1, 1, 10}), ops, sing);
        verifica(ops == 18, "matriz do enunciado (n = 3): 18 operacoes");
    }

    std::printf("[7] Gauss-Jordan x Gauss (P2)\n");
    {
        std::srand(777);
        bool mesmoDet = true, mesmoSing = true;
        for (int n = 1; n <= 12; ++n) {
            for (int rep = 0; rep < 30; ++rep) {
                Matriz M(n);
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) M(i, j) = (std::rand() % 2001 - 1000) / 100.0;
                // De vez em quando forca uma matriz singular (ultima linha = soma das outras).
                if (n >= 2 && rep % 5 == 0)
                    for (int j = 0; j < n; ++j) {
                        double s = 0.0;
                        for (int i = 0; i < n - 1; ++i) s += M(i, j);
                        M(n - 1, j) = s;
                    }
                long long og = 0, oj = 0;
                bool sg, sj;
                double dg = detGauss(M, og, sg);
                double dj = detGaussJordan(M, oj, sj);
                if (sg != sj) mesmoSing = false;
                if (!sg && !sj && !perto(dg, dj, 1e-8)) {
                    mesmoDet = false;
                    std::printf("    n=%d rep=%d: gauss=%.12g gauss-jordan=%.12g\n", n, rep, dg, dj);
                }
            }
        }
        verifica(mesmoSing, "os dois metodos concordam sobre singularidade (n = 1..12)");
        verifica(mesmoDet, "os dois metodos dao o mesmo determinante (n = 1..12)");
    }
    {
        // Gauss-Jordan faz mais contas que Gauss a partir de n = 3 (zera acima e abaixo do pivo).
        // Para n = 1 e n = 2 os dois empatam (5 operacoes em n = 2).
        bool ok = true;
        std::printf("      n   ops Gauss   ops Gauss-Jordan\n");
        for (int n = 1; n <= 10; ++n) {
            Matriz M(n);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) M(i, j) = (i == j) ? n + 1.0 : 1.0 / (1 + i + j);
            long long og = 0, oj = 0;
            bool s1, s2;
            detGauss(M, og, s1);
            detGaussJordan(M, oj, s2);
            std::printf("    %3d %11lld %18lld\n", n, og, oj);
            if ((n <= 2 && oj != og) || (n >= 3 && oj <= og)) ok = false;
        }
        verifica(ok, "Gauss-Jordan empata ate n = 2 e custa mais que Gauss para n >= 3");
    }

    std::printf("\n%d testes, %d falha(s)\n", total, falhas);
    return falhas == 0 ? 0 : 1;
}
