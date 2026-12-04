#include "GaussJordan.h"

#include <cmath>
#include <utility>

double detGaussJordan(const Matriz& A, long long& operacoes, bool& singular) {
    const int n = A.n;
    singular = false;
    if (n == 0) return 1.0;

    Matriz M = A;

    double maior = 0.0;
    for (double x : M.dados)
        if (std::fabs(x) > maior) maior = std::fabs(x);
    const double tolerancia = 1e-12 * maior;

    double det = 1.0;

    for (int k = 0; k < n; ++k) {
        // 1) Pivoteamento parcial.
        int linhaPivo = k;
        for (int i = k + 1; i < n; ++i)
            if (std::fabs(M(i, k)) > std::fabs(M(linhaPivo, k))) linhaPivo = i;

        if (std::fabs(M(linhaPivo, k)) <= tolerancia) {
            singular = true;
            return 0.0;
        }

        if (linhaPivo != k) {
            for (int j = 0; j < n; ++j) std::swap(M(k, j), M(linhaPivo, j));
            det = -det;
        }

        // 2) Acumula o pivo no determinante e normaliza a linha k (pivo -> 1).
        const double pivo = M(k, k);
        det *= pivo;
        ++operacoes;

        for (int j = k + 1; j < n; ++j) {
            M(k, j) /= pivo;
            ++operacoes;
        }
        M(k, k) = 1.0;

        // 3) Zera a coluna k em todas as outras linhas (acima e abaixo).
        //    Colunas < k ja sao zero na linha k, entao basta atualizar j > k.
        for (int i = 0; i < n; ++i) {
            if (i == k) continue;
            const double m = M(i, k);
            for (int j = k + 1; j < n; ++j) {
                M(i, j) -= m * M(k, j);
                operacoes += 2;
            }
            M(i, k) = 0.0;
        }
    }

    return det;
}
