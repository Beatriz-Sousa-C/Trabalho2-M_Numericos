// A funcao executarLote() e chamada a partir do menu (Interface.cpp).
#include "teste.h"
#include "InterfaceMetodo.h"

#include <cfloat>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>


// Cria um Sistema a partir de uma lista de numeros (C linha a linha) e de v
static Sistema montar(int n, double a, const std::vector<double>& c, const std::vector<double>& v) {
    Sistema s;
    s.n = n;
    s.a = a;
    s.C = Matriz(n);
    s.v = Vetor(n);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) s.C(i, j) = c[static_cast<size_t>(i) * n + j];
    for (int i = 0; i < n; ++i) s.v[i] = v[i];
    return s;
}

// Calcula v = C * d. Usado para criar casos com solucao exata conhecida:
// escolhe-se d primeiro e o vetor v sai da multiplicacao
static Vetor multiplicar(const Matriz& C, const Vetor& d) {
    Vetor v(C.n);
    for (int i = 0; i < C.n; ++i) {
        double soma = 0.0;
        for (int j = 0; j < C.n; ++j) soma += C(i, j) * d[j];
        v[i] = soma;
    }
    return v;
}

// Caso com solucao exata: recebe C e d, calcula v = C d
static CasoTeste casoComExata(const std::string& nome, const std::string& desc, int n, double a,
                              const std::vector<double>& c, const std::vector<double>& d) {
    CasoTeste t;
    t.nome = nome;
    t.descricao = desc;
    t.s = montar(n, a, c, std::vector<double>(n, 0.0));
    t.temExata = true;
    t.dExata = Vetor(n);
    for (int i = 0; i < n; ++i) t.dExata[i] = d[i];
    t.s.v = multiplicar(t.s.C, t.dExata);
    return t;
}

// Caso sem solucao exata conhecida (so a referencia independente confere)
static CasoTeste casoSimples(const std::string& nome, const std::string& desc, int n, double a,
                             const std::vector<double>& c, const std::vector<double>& v) {
    CasoTeste t;
    t.nome = nome;
    t.descricao = desc;
    t.s = montar(n, a, c, v);
    return t;
}

std::vector<CasoTeste> gerarCasos() {
    std::vector<CasoTeste> casos;
    const std::vector<double> padrao = {10, 1, 1, 1, 10, 1, 1, 1, 10};

    // Calibracao (item c) e analise (item e) do enunciado: a = 1, v = {12, 12, 12}
    casos.push_back(casoComExata("padrao", "Sistema de calibracao do enunciado (a = 1)", 3, 1.0,
                                 padrao, {1, 1, 1}));
    // Mesmo sistema, variando so o parametro a
    casos.push_back(casoComExata("padrao_a3", "Enunciado com a = 3: amplitude exatamente no limite", 3, 3.0,
                                 padrao, {1, 1, 1}));
    casos.push_back(casoComExata("padrao_a4", "Enunciado com a = 4: amplitude acima do limite", 3, 4.0,
                                 padrao, {1, 1, 1}));
    // Variacao de v (item d) com a mesma matriz C
    casos.push_back(casoComExata("v_variado", "Mesma C do enunciado, outro v (d = 1, 2, 3)", 3, 1.0,
                                 padrao, {1, 2, 3}));
    casos.push_back(casoComExata("v_negativo", "Mesma C, deslocamento negativo |d2| = 3,5 > 3", 3, 1.0,
                                 padrao, {0.5, -3.5, 2}));
    // Variacao de C (item d)
    casos.push_back(casoComExata("pivo_zero", "C com zero na posicao (1,1): exige troca de linha", 3, 1.0,
                                 {0, 2, 1, 1, 1, 1, 2, 1, 0}, {1, 1, 1}));
    casos.push_back(casoComExata("c_4x4", "C 4x4 nao simetrica e sem diagonal dominante", 4, 1.2,
                                 {2, -1, 0, 3, 1, 3, -2, 0, 0, 1, 4, -1, 5, 0, 1, 2}, {1, -1, 2, 0.5}));
    casos.push_back(casoComExata("n1", "Um pendulo so (n = 1)", 1, 1.0, {4}, {0.5}));
    // Mesmos dados dos arquivos da pasta exemplos
    casos.push_back(casoComExata("arquivo_rompe", "exemplos/rompe.txt: a = 2, d1 = 2, amplitude 4 cm", 2, 2.0,
                                 {1, 0, 0, 1}, {2, 1}));
    casos.push_back(casoSimples("singular", "exemplos/singular.txt: linha 3 = linha 1 + linha 2", 3, 1.0,
                                {1, 2, 3, 4, 5, 6, 5, 7, 9}, {1, 2, 3}));
    // Casos dificeis numericamente
    casos.push_back(casoComExata("quase_singular", "Linhas quase iguais (diferem em 1e-10)", 2, 1.0,
                                 {1, 1, 1, 1 + 1e-10}, {1, 1}));
    {
        // Matriz de Hilbert 6x6, H(i,j) = 1/(i+j+1): exemplo classico de mal condicionamento
        std::vector<double> h(36);
        for (int i = 0; i < 6; ++i)
            for (int j = 0; j < 6; ++j) h[static_cast<size_t>(i) * 6 + j] = 1.0 / (i + j + 1);
        casos.push_back(casoComExata("hilbert6", "Matriz de Hilbert 6x6 (mal condicionada)", 6, 1.0, h,
                                     std::vector<double>(6, 1.0)));
    }

    // Sistemas aleatorios de varios tamanhos, com semente fixa (sempre os mesmos numeros)
    // C tem diagonal dominante (|C_ii| > soma dos outros |C_ij| da linha), o que garante
    // det(C) != 0. d e escolhido antes, com 2 casas, e v = C d
    std::mt19937 gerador(2026);
    std::uniform_real_distribution<double> foraDiag(-5.0, 5.0), folga(1.0, 5.0), desl(-2.0, 2.0), param(0.5, 2.0);
    for (int n : {2, 3, 4, 5, 6, 8, 10, 15, N_MAX}) {
        std::vector<double> c(static_cast<size_t>(n) * n), d(n);
        for (int i = 0; i < n; ++i) {
            double somaLinha = 0.0;
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                double x = std::round(foraDiag(gerador) * 10) / 10;   // 1 casa decimal
                c[static_cast<size_t>(i) * n + j] = x;
                somaLinha += std::fabs(x);
            }
            c[static_cast<size_t>(i) * n + i] = std::round((somaLinha + folga(gerador)) * 10) / 10;
            d[i] = std::round(desl(gerador) * 100) / 100;
        }
        double a = std::round(param(gerador) * 10) / 10;
        casos.push_back(casoComExata("aleatorio_n" + std::to_string(n),
                                     "Aleatorio " + std::to_string(n) + "x" + std::to_string(n) +
                                         " com diagonal dominante",
                                     n, a, c, d));
    }
    return casos;
}

// Eliminacao de Gauss na matriz aumentada [C | v], em long double, seguida de
// substituicao regressiva. Nao calcula determinantes: e um caminho diferente da
// regra de Cramer, por isso serve para conferir as respostas
bool resolverReferencia(const Sistema& s, Vetor& d) {
    const int n = s.n;
    std::vector<std::vector<long double>> M(n, std::vector<long double>(n + 1));
    long double maior = 0.0L;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            M[i][j] = s.C(i, j);
            maior = std::max(maior, std::fabs(M[i][j]));
        }
        M[i][n] = s.v[i];
    }
    const long double tolerancia = 1e-12L * maior;   // mesmo criterio de "numericamente nulo" do grupo

    for (int k = 0; k < n; ++k) {
        int p = k;
        for (int i = k + 1; i < n; ++i)
            if (std::fabs(M[i][k]) > std::fabs(M[p][k])) p = i;
        if (std::fabs(M[p][k]) <= tolerancia) return false;
        std::swap(M[k], M[p]);
        for (int i = k + 1; i < n; ++i) {
            long double m = M[i][k] / M[k][k];
            for (int j = k; j <= n; ++j) M[i][j] -= m * M[k][j];
        }
    }
    d = Vetor(n);
    for (int i = n - 1; i >= 0; --i) {
        long double soma = M[i][n];
        for (int j = i + 1; j < n; ++j) soma -= M[i][j] * static_cast<long double>(d[j]);
        d[i] = static_cast<double>(soma / M[i][i]);
    }
    return true;
}

// Numero de condicao na norma infinito: cond(C) = ||C|| * ||C^-1||
// C^-1 e montada coluna por coluna com a propria referencia (C x = e_j)
// Indica quantos digitos podem se perder: erro relativo ~ cond * 1e-16
static double numeroCondicao(const Sistema& s) {
    const int n = s.n;
    double normaC = 0.0;
    for (int i = 0; i < n; ++i) {
        double linha = 0.0;
        for (int j = 0; j < n; ++j) linha += std::fabs(s.C(i, j));
        normaC = std::max(normaC, linha);
    }
    std::vector<double> somaLinhaInv(n, 0.0);
    Sistema e = s;
    for (int j = 0; j < n; ++j) {
        for (int i = 0; i < n; ++i) e.v[i] = (i == j) ? 1.0 : 0.0;
        Vetor coluna;
        if (!resolverReferencia(e, coluna)) return std::numeric_limits<double>::infinity();
        for (int i = 0; i < n; ++i) somaLinhaInv[i] += std::fabs(coluna[i]);
    }
    double normaInv = 0.0;
    for (double x : somaLinhaInv) normaInv = std::max(normaInv, x);
    return normaC * normaInv;
}

static double maiorAbs(const Vetor& v) {
    double m = 0.0;
    for (double x : v.x) m = std::max(m, std::fabs(x));
    return m;
}

// Texto seguro para CSV: troca virgula e quebra de linha
static std::string limpar(std::string t) {
    for (char& c : t) {
        if (c == ',') c = ';';
        if (c == '\n' || c == '\r') c = ' ';
    }
    return t;
}

static std::string num(double x) {
    if (std::isinf(x)) return x > 0 ? "inf" : "-inf";
    if (std::isnan(x)) return "";
    std::ostringstream o;
    o << std::setprecision(15) << x;
    return o.str();
}

bool executarLote(const std::string& caminhoCSV) {
    std::ofstream csv(caminhoCSV);
    if (!csv) {
        std::cout << "Nao foi possivel criar " << caminhoCSV << "\n";
        return false;
    }
    csv << "caso,descricao,metodo,n,a,i,d_i,amplitude_i,rompe_i,d_ref_i,erro_ref_i,d_exata_i,"
           "detC,max_amplitude,a_critico,rompe,residuo,operacoes,cond,erro_ref_max,validacao,"
           "sucesso,singular,mensagem\n";

    struct Metodo { const char* nome; FuncaoDet det; };
    const Metodo metodos[2] = {{"Cramer + Gauss", detGauss}, {"Cramer + Gauss-Jordan", detGaussJordan}};

    std::vector<CasoTeste> casos = gerarCasos();
    int conferem = 0, total = 0;

    std::printf("\n%-16s %3s %-22s %-5s %10s %-5s %9s %6s %10s %9s  %s\n", "caso", "n", "metodo", "ok?",
                "max|a*d|", "rompe", "residuo", "ops", "cond", "erro_ref", "validacao");
    std::printf("%s\n", std::string(118, '-').c_str());

    for (const CasoTeste& t : casos) {
        Vetor dRef;
        const bool refOk = resolverReferencia(t.s, dRef);
        const double cond = refOk ? numeroCondicao(t.s) : std::numeric_limits<double>::infinity();

        for (const Metodo& m : metodos) {
            Resultado r = resolverCramer(t.s, m.det, m.nome);

            // Validacao contra a referencia independente
            //  - Referencia diz "singular": o metodo tambem tem de recusar o sistema
            //  - Caso contrario: erro relativo dentro do esperado para o condicionamento,
            //    tolerancia = 100 * cond(C) * eps (eps = 2,2e-16), com piso de 1e-12
            double erroMax = std::numeric_limits<double>::quiet_NaN();
            std::string validacao;
            if (!refOk) {
                validacao = (!r.sucesso && r.singular) ? "confere" : "diverge";
            } else if (!r.sucesso) {
                validacao = "diverge";
            } else {
                erroMax = 0.0;
                for (int i = 0; i < t.s.n; ++i) erroMax = std::max(erroMax, std::fabs(r.d[i] - dRef[i]));
                const double rel = erroMax / std::max(1.0, maiorAbs(dRef));
                const double tol = std::max(1e-12, 100.0 * cond * DBL_EPSILON);
                validacao = (rel <= tol) ? "confere" : "diverge";
            }
            ++total;
            if (validacao == "confere") ++conferem;

            // Uma linha por pendulo (ou uma linha so, com i = 0, se o metodo falhou)
            const int linhas = r.sucesso ? t.s.n : 1;
            for (int k = 0; k < linhas; ++k) {
                const bool temI = r.sucesso;
                csv << t.nome << ',' << limpar(t.descricao) << ',' << m.nome << ',' << t.s.n << ','
                    << num(t.s.a) << ',' << (temI ? k + 1 : 0) << ','
                    << (temI ? num(r.d[k]) : "") << ',' << (temI ? num(r.amplitude[k]) : "") << ','
                    << (temI ? (std::fabs(r.amplitude[k]) > LIMITE_AMPLITUDE ? "1" : "0") : "") << ','
                    << (temI && refOk ? num(dRef[k]) : "") << ','
                    << (temI && refOk ? num(std::fabs(r.d[k] - dRef[k])) : "") << ','
                    << (temI && t.temExata ? num(t.dExata[k]) : "") << ','
                    << num(r.detC) << ',' << (r.sucesso ? num(r.maxAmplitude) : "") << ','
                    << (r.sucesso ? num(r.aCritico) : "") << ',' << (r.rompe ? 1 : 0) << ','
                    << (r.sucesso ? num(r.residuo) : "") << ',' << r.operacoes << ',' << num(cond) << ','
                    << num(erroMax) << ',' << validacao << ',' << (r.sucesso ? 1 : 0) << ','
                    << (r.singular ? 1 : 0) << ',' << limpar(r.mensagem) << '\n';
            }

            // Linha do resumo na tela
            char amp[16] = "-", erro[16] = "-";
            if (r.sucesso) std::snprintf(amp, sizeof amp, "%.6g", r.maxAmplitude);
            if (!std::isnan(erroMax)) std::snprintf(erro, sizeof erro, "%.1e", erroMax);
            std::printf("%-16s %3d %-22s %-5s %10s %-5s %9.1e %6lld %10.2e %9s  %s\n", t.nome.c_str(), t.s.n,
                        m.nome, r.sucesso ? "sim" : "nao", amp, r.rompe ? "SIM" : "nao", r.residuo,
                        r.operacoes, cond, erro, validacao.c_str());
        }
    }
    std::printf("\n%d execucoes, %d conferem com a referencia independente.\n", total, conferem);
    std::printf("Arquivo gravado: %s\n", caminhoCSV.c_str());
    return true;
}
