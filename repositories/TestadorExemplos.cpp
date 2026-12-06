#include "TestadorExemplos.h"

#include "InterfaceMetodo.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

class LeitorNumericoJson {
public:
    explicit LeitorNumericoJson(const std::string& texto) : texto_(texto) {}

    bool lerVetor(std::vector<double>& valores) {
        valores.clear();
        if (!consumir('[')) return false;
        ignorarEspacos();
        if (consumir(']')) return restanteVazio();

        while (true) {
            double valor = 0.0;
            if (!lerNumero(valor)) return false;
            valores.push_back(valor);
            ignorarEspacos();
            if (consumir(']')) return restanteVazio();
            if (!consumir(',')) return false;
        }
    }

    bool lerMatriz(Matriz& matriz, int n) {
        if (!consumir('[')) return false;
        matriz = Matriz(n);
        ignorarEspacos();
        for (int i = 0; i < n; ++i) {
            if (!consumir('[')) return false;
            for (int j = 0; j < n; ++j) {
                double valor = 0.0;
                if (!lerNumero(valor)) return false;
                matriz(i, j) = valor;
                ignorarEspacos();
                if (j + 1 < n && !consumir(',')) return false;
            }
            if (!consumir(']')) return false;
            ignorarEspacos();
            if (i + 1 < n && !consumir(',')) return false;
        }
        if (!consumir(']')) return false;
        return restanteVazio();
    }

private:
    const std::string& texto_;
    std::size_t posicao_ = 0;

    void ignorarEspacos() {
        while (posicao_ < texto_.size() &&
               (texto_[posicao_] == ' ' || texto_[posicao_] == '\n' ||
                texto_[posicao_] == '\r' || texto_[posicao_] == '\t')) {
            ++posicao_;
        }
    }

    bool consumir(char esperado) {
        ignorarEspacos();
        if (posicao_ >= texto_.size() || texto_[posicao_] != esperado) return false;
        ++posicao_;
        ignorarEspacos();
        return true;
    }

    bool lerNumero(double& valor) {
        ignorarEspacos();
        if (posicao_ >= texto_.size()) return false;
        char* fim = nullptr;
        valor = std::strtod(texto_.c_str() + posicao_, &fim);
        if (fim == texto_.c_str() + posicao_ || !std::isfinite(valor)) return false;
        posicao_ = static_cast<std::size_t>(fim - texto_.c_str());
        ignorarEspacos();
        return true;
    }

    bool restanteVazio() {
        ignorarEspacos();
        return posicao_ == texto_.size();
    }
};

bool executar(sqlite3* db, const char* sql, std::string& erro) {
    char* mensagem = nullptr;
    const int codigo = sqlite3_exec(db, sql, nullptr, nullptr, &mensagem);
    if (codigo != SQLITE_OK) {
        erro = mensagem != nullptr ? mensagem : sqlite3_errmsg(db);
        sqlite3_free(mensagem);
        return false;
    }
    sqlite3_free(mensagem);
    return true;
}

std::string serializarVetor(const Vetor& vetor) {
    std::ostringstream json;
    json << std::setprecision(17) << '[';
    for (int i = 0; i < vetor.tamanho(); ++i) {
        if (i != 0) json << ',';
        json << vetor[i];
    }
    json << ']';
    return json.str();
}

bool gravarResultado(sqlite3* db, sqlite3_stmt* insercao, int metodoId,
                     int sistemaId, const Resultado& resultado,
                     long long tempoNs, double normaV, std::string& erro) {
    sqlite3_reset(insercao);
    sqlite3_clear_bindings(insercao);
    sqlite3_bind_int(insercao, 1, metodoId);
    sqlite3_bind_int(insercao, 2, sistemaId);

    if (resultado.sucesso) {
        const std::string deslocamentos = serializarVetor(resultado.d);
        sqlite3_bind_text(insercao, 3, deslocamentos.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(insercao, 4, resultado.residuo);
        if (normaV > 0.0) {
            sqlite3_bind_double(insercao, 5, resultado.residuo / normaV);
        } else if (resultado.residuo == 0.0) {
            sqlite3_bind_double(insercao, 5, 0.0);
        } else {
            sqlite3_bind_null(insercao, 5);
        }
    } else {
        sqlite3_bind_null(insercao, 3);
        sqlite3_bind_double(insercao, 4, resultado.residuo);
        sqlite3_bind_null(insercao, 5);
    }

    sqlite3_bind_int64(insercao, 6, tempoNs);
    sqlite3_bind_int64(insercao, 7, resultado.operacoes);
    sqlite3_bind_int(insercao, 8, resultado.sucesso ? 1 : 0);
    sqlite3_bind_text(insercao, 9, resultado.mensagem.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(insercao) != SQLITE_DONE) {
        erro = sqlite3_errmsg(db);
        return false;
    }
    return true;
}

Resultado resolverCramerGauss(const Sistema& sistema) {
    return resolverCramer(sistema, detGauss, "Cramer + Gauss");
}

Resultado resolverCramerGaussJordan(const Sistema& sistema) {
    return resolverCramer(sistema, detGaussJordan, "Cramer + Gauss-Jordan");
}

struct MetodoBenchmark {
    int id;
    const char* nome;
    Resultado (*resolver)(const Sistema&);
};

const MetodoBenchmark METODOS_BENCHMARK[] = {
    {1, "Cramer + Gauss", resolverCramerGauss},
    {2, "Cramer + Gauss-Jordan", resolverCramerGaussJordan},
    {3, "Gauss direto", resolverGaussDireto},
    {4, "Gauss-Jordan direto", resolverGaussJordanDireto}
};

} // namespace

bool executarTestesExemplos(sqlite3* db, int repeticoes, std::string& erro) {
    if (db == nullptr) {
        erro = "A conexao com o banco nao esta aberta.";
        return false;
    }
    if (repeticoes <= 0) {
        erro = "O numero de repeticoes precisa ser maior que zero.";
        return false;
    }

    sqlite3_stmt* consulta = nullptr;
    sqlite3_stmt* insercao = nullptr;
    const char* sqlConsulta =
        "SELECT id, n, a, matriz_c, vetor_v FROM sistemas ORDER BY id;";
    const char* sqlInsercao =
        "INSERT INTO execucoes "
        "(metodo_id, sistema_id, deslocamentos, residuo, erro_relativo, "
        "tempo_ns, operacoes, sucesso, mensagem) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);";

    if (sqlite3_prepare_v2(db, sqlConsulta, -1, &consulta, nullptr) != SQLITE_OK ||
        sqlite3_prepare_v2(db, sqlInsercao, -1, &insercao, nullptr) != SQLITE_OK) {
        erro = sqlite3_errmsg(db);
        sqlite3_finalize(consulta);
        sqlite3_finalize(insercao);
        return false;
    }

    if (!executar(db, "BEGIN IMMEDIATE;", erro)) {
        sqlite3_finalize(consulta);
        sqlite3_finalize(insercao);
        return false;
    }

    int totalSistemas = 0;
    int totalExecucoes = 0;
    bool sucesso = true;
    int codigo = SQLITE_DONE;
    for (int repeticao = 0; repeticao < repeticoes && sucesso; ++repeticao) {
        if (repeticao != 0) sqlite3_reset(consulta);
        int sistemasNestaRepeticao = 0;
        while ((codigo = sqlite3_step(consulta)) == SQLITE_ROW) {
            const int sistemaId = sqlite3_column_int(consulta, 0);
            const int n = sqlite3_column_int(consulta, 1);
            const double a = sqlite3_column_double(consulta, 2);
            const auto* matrizTexto = reinterpret_cast<const char*>(sqlite3_column_text(consulta, 3));
            const auto* vetorTexto = reinterpret_cast<const char*>(sqlite3_column_text(consulta, 4));

            Sistema sistema;
            sistema.n = n;
            sistema.a = a;
            std::vector<double> valoresV;
            if (n <= 0 || n > N_MAX || matrizTexto == nullptr || vetorTexto == nullptr ||
                !LeitorNumericoJson(matrizTexto).lerMatriz(sistema.C, n) ||
                !LeitorNumericoJson(vetorTexto).lerVetor(valoresV) ||
                static_cast<int>(valoresV.size()) != n) {
                erro = "Dados invalidos ou dimensoes inconsistentes no sistema id=" +
                       std::to_string(sistemaId) + ".";
                sucesso = false;
                break;
            }
            sistema.v = Vetor(n);
            for (int i = 0; i < n; ++i) sistema.v[i] = valoresV[static_cast<std::size_t>(i)];

            double normaV = 0.0;
            for (int i = 0; i < n; ++i) normaV = std::max(normaV, std::fabs(sistema.v[i]));

            ++sistemasNestaRepeticao;

            for (const MetodoBenchmark& metodo : METODOS_BENCHMARK) {
                const auto inicio = std::chrono::steady_clock::now();
                Resultado resultado = metodo.resolver(sistema);
                const auto fim = std::chrono::steady_clock::now();
                const auto tempoNs = std::chrono::duration_cast<std::chrono::nanoseconds>(fim - inicio).count();

                if (!gravarResultado(db, insercao, metodo.id, sistemaId,
                                     resultado, tempoNs, normaV, erro)) {
                    sucesso = false;
                    break;
                }
                ++totalExecucoes;
            }
            if (!sucesso) break;
        }

        if (sucesso && codigo != SQLITE_DONE) {
            erro = sqlite3_errmsg(db);
            sucesso = false;
        }
        if (sucesso && sistemasNestaRepeticao == 0) {
            erro = "A tabela sistemas nao contem exemplos para executar.";
            sucesso = false;
        }
        if (sucesso) totalSistemas = sistemasNestaRepeticao;
    }

    sqlite3_finalize(consulta);
    sqlite3_finalize(insercao);
    if (sucesso) {
        sucesso = executar(db, "COMMIT;", erro);
    }
    if (!sucesso) {
        std::string erroRollback;
        executar(db, "ROLLBACK;", erroRollback);
        return false;
    }

    std::cout << repeticoes << " repeticoes x " << totalSistemas << " sistemas x "
              << (sizeof(METODOS_BENCHMARK) / sizeof(METODOS_BENCHMARK[0])) << " metodos; "
              << totalExecucoes << " execucoes gravadas em execucoes.\n";
    return true;
}
