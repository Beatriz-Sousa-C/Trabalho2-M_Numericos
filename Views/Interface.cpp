// Interface.cpp - Leitura, validacao, impressao e menu. (P1)
#include "Interface.h"
#include "InterfaceMetodo.h"
#include "Graficos.h"
#include "teste.h"

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

using std::cin;
using std::cout;
using std::string;

// Converte texto em double. Rejeita lixo ("3x"), NaN e infinito.
static bool paraDouble(const string& t, double& out) {
    if (t.empty()) return false;
    char* fim = nullptr;
    out = std::strtod(t.c_str(), &fim);
    if (*fim != '\0') return false;
    return std::isfinite(out);
}

static bool paraInt(const string& t, int& out) {
    double d;
    if (!paraDouble(t, d)) return false;
    if (d != std::floor(d) || d < -1e9 || d > 1e9) return false;
    out = static_cast<int>(d);
    return true;
}

// Troca virgula decimal por ponto (usuario brasileiro digita 2,5).
static string normalizar(string t) {
    for (char& c : t) if (c == ',') c = '.';
    return t;
}

// Le uma linha do teclado; retorna false em EOF.
static bool lerLinha(const string& prompt, string& linha) {
    cout << prompt;
    cout.flush();
    return static_cast<bool>(std::getline(cin, linha));
}

static bool pedirDouble(const string& prompt, double& out) {
    string l;
    while (true) {
        if (!lerLinha(prompt, l)) return false;
        if (paraDouble(normalizar(l), out)) return true;
        cout << "  Valor invalido. Digite um numero (ex.: 2.5).\n";
    }
}

static bool pedirInt(const string& prompt, int& out) {
    string l;
    while (true) {
        if (!lerLinha(prompt, l)) return false;
        if (paraInt(l, out)) return true;
        cout << "  Valor invalido. Digite um numero inteiro.\n";
    }
}

// sistema padrao

Sistema sistemaPadrao() {
    Sistema s;
    s.n = 3;
    s.a = 1.0;
    s.C = Matriz(3);
    const double c[3][3] = {{10, 1, 1}, {1, 10, 1}, {1, 1, 10}};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) s.C(i, j) = c[i][j];
    s.v = Vetor(3);
    for (int i = 0; i < 3; ++i) s.v[i] = 12.0;
    return s;
}

// validacao

bool validarSistema(const Sistema& s, string& erro) {
    if (s.n < 1 || s.n > N_MAX) {
        erro = "n deve estar entre 1 e " + std::to_string(N_MAX) + " (recebido " + std::to_string(s.n) + ").";
        return false;
    }
    if (!std::isfinite(s.a) || s.a <= 0.0) {
        erro = "O parametro a deve ser um numero positivo.";
        return false;
    }
    if (s.C.n != s.n || s.C.dados.size() != static_cast<size_t>(s.n) * s.n) {
        erro = "A matriz C nao tem dimensao n x n.";
        return false;
    }
    if (s.v.tamanho() != s.n) {
        erro = "O vetor v nao tem n elementos.";
        return false;
    }
    for (double x : s.C.dados)
        if (!std::isfinite(x)) { erro = "A matriz C contem valor invalido (NaN/infinito)."; return false; }
    for (double x : s.v.x)
        if (!std::isfinite(x)) { erro = "O vetor v contem valor invalido (NaN/infinito)."; return false; }
    return true;
}

// leitura

bool lerTeclado(Sistema& s, string& erro) {
    Sistema t;
    if (!pedirInt("Numero de pendulos n (1 a " + std::to_string(N_MAX) + "): ", t.n)) {
        erro = "Entrada encerrada.";
        return false;
    }
    if (t.n < 1 || t.n > N_MAX) {
        erro = "n deve estar entre 1 e " + std::to_string(N_MAX) + ".";
        return false;
    }
    if (!pedirDouble("Parametro a (> 0): ", t.a)) { erro = "Entrada encerrada."; return false; }
    t.C = Matriz(t.n);
    t.v = Vetor(t.n);
    cout << "Matriz C (" << t.n << "x" << t.n << "):\n";
    for (int i = 0; i < t.n; ++i)
        for (int j = 0; j < t.n; ++j)
            if (!pedirDouble("  C[" + std::to_string(i + 1) + "][" + std::to_string(j + 1) + "] = ", t.C(i, j))) {
                erro = "Entrada encerrada.";
                return false;
            }
    cout << "Vetor v (" << t.n << " termos independentes):\n";
    for (int i = 0; i < t.n; ++i)
        if (!pedirDouble("  v[" + std::to_string(i + 1) + "] = ", t.v[i])) { erro = "Entrada encerrada."; return false; }
    if (!validarSistema(t, erro)) return false;
    s = t;
    return true;
}

// Formato do arquivo (comentarios com '#', separadores: espaco, tab ou quebra de linha):
//   n
//   a
//   C  (n*n numeros, linha a linha)
//   v  (n numeros)
bool lerArquivo(const string& caminho, Sistema& s, string& erro) {
    std::ifstream f(caminho);
    if (!f) {
        erro = "Nao foi possivel abrir o arquivo '" + caminho + "'.";
        return false;
    }
    std::vector<string> tokens;
    string linha;
    while (std::getline(f, linha)) {
        size_t p = linha.find('#');
        if (p != string::npos) linha.erase(p);
        std::istringstream iss(normalizar(linha));
        string t;
        while (iss >> t) tokens.push_back(t);
    }
    if (tokens.size() < 2) {
        erro = "Arquivo incompleto: esperado n e a.";
        return false;
    }
    Sistema t;
    if (!paraInt(tokens[0], t.n) || t.n < 1 || t.n > N_MAX) {
        erro = "n invalido no arquivo (esperado inteiro entre 1 e " + std::to_string(N_MAX) + ").";
        return false;
    }
    if (!paraDouble(tokens[1], t.a)) {
        erro = "Parametro a invalido no arquivo.";
        return false;
    }
    size_t esperado = 2 + static_cast<size_t>(t.n) * t.n + t.n;
    if (tokens.size() != esperado) {
        erro = "Quantidade de numeros incorreta: esperado " + std::to_string(esperado) +
               " (n, a, " + std::to_string(t.n * t.n) + " de C e " + std::to_string(t.n) +
               " de v), encontrado " + std::to_string(tokens.size()) + ".";
        return false;
    }
    t.C = Matriz(t.n);
    t.v = Vetor(t.n);
    size_t k = 2;
    for (int i = 0; i < t.n; ++i)
        for (int j = 0; j < t.n; ++j, ++k)
            if (!paraDouble(tokens[k], t.C(i, j))) {
                erro = "Valor invalido em C: '" + tokens[k] + "'.";
                return false;
            }
    for (int i = 0; i < t.n; ++i, ++k)
        if (!paraDouble(tokens[k], t.v[i])) {
            erro = "Valor invalido em v: '" + tokens[k] + "'.";
            return false;
        }
    if (!validarSistema(t, erro)) return false;
    s = t;
    return true;
}

// impressao

void imprimirSistema(const Sistema& s) {
    cout << "\n=== Sistema C d = v ===\n";
    cout << "n = " << s.n << "   a = " << s.a << "\n\n";
    cout << std::setprecision(6);
    for (int i = 0; i < s.n; ++i) {
        cout << "  [ ";
        for (int j = 0; j < s.n; ++j) cout << std::setw(10) << s.C(i, j) << " ";
        cout << "]  d" << (i + 1) << "   =   " << std::setw(10) << s.v[i] << "\n";
    }
    cout << "\n";
}

void imprimirResultado(const Resultado& r, const Sistema& s) {
    cout << "\n=== Resultado: " << r.metodo << " ===\n";
    if (!r.sucesso) {
        cout << "Falha: " << r.mensagem << "\n";
        cout << "Operacoes realizadas: " << r.operacoes << "\n";
        return;
    }
    cout << std::setprecision(8);
    cout << "det(C) = " << r.detC << "\n\n";
    cout << std::setw(4) << "i" << std::setw(18) << "d_i" << std::setw(18) << "a*d_i (amplitude)"
         << std::setw(12) << "Situacao" << "\n";
    for (int i = 0; i < s.n; ++i) {
        double amp = r.amplitude[i];
        cout << std::setw(4) << (i + 1) << std::setw(18) << r.d[i] << std::setw(18) << amp
             << std::setw(12) << (std::fabs(amp) > LIMITE_AMPLITUDE ? "ROMPE" : "ok") << "\n";
    }
    cout << "\nMaior amplitude |a*d_i| = " << r.maxAmplitude << " cm (limite " << LIMITE_AMPLITUDE << " cm)\n";
    if (std::isinf(r.aCritico))
        cout << "Valor critico a_crit = infinito (nenhum pendulo rompe, qualquer que seja a)\n";
    else
        cout << "Valor critico a_crit = " << r.aCritico << "\n";
    cout << "Residuo ||C d - v|| = " << std::scientific << r.residuo << std::defaultfloat << "\n";
    cout << "Operacoes aritmeticas: " << r.operacoes << "\n";
    if (r.rompe)
        cout << ">>> ATENCAO: pelo menos um pendulo ultrapassa o limite e PODE ROMPER.\n";
    else
        cout << ">>> Nenhum pendulo ultrapassa o limite: sistema seguro.\n";
}

void imprimirComparacao(const Resultado& g, const Resultado& j) {
    cout << "\n=== Comparacao Gauss x Gauss-Jordan ===\n";
    cout << std::setw(24) << "" << std::setw(16) << "Gauss" << std::setw(16) << "Gauss-Jordan" << "\n";
    cout << std::setw(24) << "Operacoes" << std::setw(16) << g.operacoes << std::setw(16) << j.operacoes << "\n";
    if (g.sucesso && j.sucesso) {
        cout << std::setprecision(8);
        cout << std::setw(24) << "det(C)" << std::setw(16) << g.detC << std::setw(16) << j.detC << "\n";
        cout << std::setw(24) << "Maior amplitude" << std::setw(16) << g.maxAmplitude << std::setw(16)
             << j.maxAmplitude << "\n";
        cout << std::setw(24) << "Residuo" << std::scientific << std::setw(16) << g.residuo << std::setw(16)
             << j.residuo << std::defaultfloat << "\n";
    }
}

// menu

static void imprimirQuadroResposta(const Resultado& g, const Resultado& j, const Sistema& s) {
    auto formatarValor = [](bool valido, double valor) {
        if (!valido) return string("--");
        std::ostringstream texto;
        texto << std::fixed << std::setprecision(6) << valor;
        return texto.str();
    };

    cout << "\n=== Quadro-resposta ===\n";
    cout << "n = " << s.n << "   a = " << s.a
         << "   (limite de amplitude: " << LIMITE_AMPLITUDE << " cm)\n";
    if (!g.sucesso) cout << "Cramer + Gauss falhou: " << g.mensagem << "\n";
    if (!j.sucesso) cout << "Cramer + Gauss-Jordan falhou: " << j.mensagem << "\n";

    cout << std::left
         << std::setw(4) << "i" << " | "
         << std::setw(13) << "d Gauss" << " | "
         << std::setw(15) << "ampl. Gauss cm" << " | "
         << std::setw(10) << "situacao" << " | "
         << std::setw(15) << "d Gauss-Jordan" << " | "
         << std::setw(15) << "ampl. G-J cm" << " | "
         << "situacao\n";

    for (int i = 0; i < s.n; ++i) {
        const bool gValido = g.sucesso && i < g.d.tamanho() && i < g.amplitude.tamanho();
        const bool jValido = j.sucesso && i < j.d.tamanho() && i < j.amplitude.tamanho();
        const string situacaoG = !gValido ? "ERRO"
            : (std::fabs(g.amplitude[i]) > LIMITE_AMPLITUDE ? "ROMPE" : "Seguro");
        const string situacaoJ = !jValido ? "ERRO"
            : (std::fabs(j.amplitude[i]) > LIMITE_AMPLITUDE ? "ROMPE" : "Seguro");

        cout << std::right
             << std::setw(4) << (i + 1) << " | "
             << std::setw(13) << formatarValor(gValido, gValido ? g.d[i] : 0.0) << " | "
             << std::setw(15) << formatarValor(gValido, gValido ? g.amplitude[i] : 0.0) << " | "
             << std::left << std::setw(10) << situacaoG << " | "
             << std::right << std::setw(15) << formatarValor(jValido, jValido ? j.d[i] : 0.0) << " | "
             << std::setw(15) << formatarValor(jValido, jValido ? j.amplitude[i] : 0.0) << " | "
             << situacaoJ << "\n";
    }
    cout << std::right;
}

void executarAmbos(const Sistema& s) {
    Resultado rg = resolverCramer(s, detGauss, "Cramer + Gauss");
    Resultado rj = resolverCramer(s, detGaussJordan, "Cramer + Gauss-Jordan");
    imprimirQuadroResposta(rg, rj, s);
}

static void mostrarMenu(bool temSistema) {
    cout << "\n================ PENDULOS - Regra de Cramer ================\n";
    cout << " 1) Usar sistema padrao (calibracao do enunciado)\n";
    cout << " 2) Digitar um sistema pelo teclado\n";
    cout << " 3) Ler um sistema de arquivo\n";
    cout << " 4) Mostrar sistema atual" << (temSistema ? "" : " (nenhum carregado)") << "\n";
    cout << " 5) Resolver com Cramer + Gauss\n";
    cout << " 6) Resolver com Cramer + Gauss-Jordan\n";
    cout << " 7) Resolver com os dois metodos e comparar\n";
    cout << " 8) Rodar todos os casos de teste e gravar resultados.csv\n";
    cout << " 9) Gerar os tres graficos SVG a partir de resultados.csv\n";
    cout << " 0) Sair\n";
}

void executarMenu() {
    Sistema s;
    bool tem = false;
    while (true) {
        mostrarMenu(tem);
        int op;
        if (!pedirInt("Opcao: ", op)) { cout << "\n"; return; }
        string erro;
        if (op == 0) return;
        if (op == 1) {
            s = sistemaPadrao();
            tem = true;
            cout << "Sistema padrao carregado.\n";
            imprimirSistema(s);
        } else if (op == 2) {
            if (lerTeclado(s, erro)) { tem = true; imprimirSistema(s); }
            else cout << "Erro: " << erro << "\n";
        } else if (op == 3) {
            string caminho;
            if (!lerLinha("Caminho do arquivo: ", caminho)) return;
            if (lerArquivo(caminho, s, erro)) { tem = true; imprimirSistema(s); }
            else cout << "Erro: " << erro << "\n";
        } else if (op == 8) {
            executarLote("resultados.csv");
        } else if (op == 9) {
            if (gerarGraficosSvg("resultados.csv", "imagem", erro)) {
                cout << "Graficos SVG gerados/substituidos na pasta imagem/.\n"
                     << "  - imagem/operacoes_por_dimensao.svg\n"
                     << "  - imagem/custo_vs_erro.svg\n"
                     << "  - imagem/amplitude_maxima.svg\n";
            } else {
                cout << "Erro ao gerar os graficos: " << erro << "\n";
            }
        } else if (op >= 4 && op <= 7) {
            if (!tem) { cout << "Carregue um sistema primeiro (opcoes 1, 2 ou 3).\n"; continue; }
            if (op == 4) imprimirSistema(s);
            else if (op == 5) imprimirResultado(resolverCramer(s, detGauss, "Cramer + Gauss"), s);
            else if (op == 6) imprimirResultado(resolverCramer(s, detGaussJordan, "Cramer + Gauss-Jordan"), s);
            else executarAmbos(s);
        } else {
            cout << "Opcao invalida.\n";
        }
    }
}
