#include "Graficos.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

struct Registro {
    std::string caso;
    std::string metodo;
    int n = 0;
    double operacoes = 0.0;
    double erro = 0.0;
    double amplitudeMaxima = 0.0;
    bool sucesso = false;
    bool temErro = false;
    bool temAmplitude = false;
};

std::vector<std::string> separarCsv(const std::string& linha) {
    std::vector<std::string> campos;
    std::string campo;
    bool entreAspas = false;
    for (std::size_t i = 0; i < linha.size(); ++i) {
        const char c = linha[i];
        if (c == '"') {
            if (entreAspas && i + 1 < linha.size() && linha[i + 1] == '"') {
                campo += '"';
                ++i;
            } else {
                entreAspas = !entreAspas;
            }
        } else if (c == ',' && !entreAspas) {
            campos.push_back(campo);
            campo.clear();
        } else {
            campo += c;
        }
    }
    campos.push_back(campo);
    return campos;
}

bool numero(const std::string& texto, double& valor) {
    if (texto.empty()) return false;
    char* fim = nullptr;
    valor = std::strtod(texto.c_str(), &fim);
    return fim != texto.c_str() && *fim == '\0' && std::isfinite(valor);
}

std::string escaparXml(const std::string& texto) {
    std::string saida;
    for (char c : texto) {
        switch (c) {
        case '&': saida += "&amp;"; break;
        case '<': saida += "&lt;"; break;
        case '>': saida += "&gt;"; break;
        case '"': saida += "&quot;"; break;
        case '\'': saida += "&apos;"; break;
        default: saida += c; break;
        }
    }
    return saida;
}

void iniciarSvg(std::ostringstream& svg, int largura, int altura, const std::string& titulo) {
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << largura
        << "\" height=\"" << altura << "\" viewBox=\"0 0 " << largura << ' ' << altura << "\">\n"
        << "<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n"
        << "<style>text{font-family:Arial,Helvetica,sans-serif;fill:#263238}"
        << ".grade{stroke:#dce3e8;stroke-width:1}.eixo{stroke:#52616b;stroke-width:1.5}"
        << ".titulo{font-size:23px;font-weight:bold}.rotulo{font-size:14px}.nota{font-size:12px;fill:#59666d}</style>\n"
        << "<text class=\"titulo\" x=\"" << largura / 2 << "\" y=\"38\" text-anchor=\"middle\">"
        << escaparXml(titulo) << "</text>\n";
}

void fecharSvg(std::ostringstream& svg) {
    svg << "</svg>\n";
}

std::string formato(double valor, int casas = 0) {
    std::ostringstream texto;
    texto << std::fixed << std::setprecision(casas) << valor;
    return texto.str();
}

bool gravar(const std::filesystem::path& caminho, const std::string& conteudo, std::string& erro) {
    std::ofstream arquivo(caminho, std::ios::binary | std::ios::trunc);
    if (!arquivo) {
        erro = "Nao foi possivel criar o arquivo '" + caminho.string() + "'.";
        return false;
    }
    arquivo << conteudo;
    if (!arquivo) {
        erro = "Falha ao gravar o arquivo '" + caminho.string() + "'.";
        return false;
    }
    return true;
}

std::string graficoOperacoes(const std::vector<Registro>& dados) {
    constexpr int W = 1000, H = 610;
    constexpr double L = 90, R = 35, T = 75, B = 100;
    const double plotW = W - L - R, plotH = H - T - B;

    std::map<int, std::vector<double>> gauss, jordan;
    for (const Registro& r : dados) {
        if (r.caso.rfind("aleatorio_n", 0) != 0 || !r.sucesso) continue;
        if (r.metodo == "Cramer + Gauss") gauss[r.n].push_back(r.operacoes);
        else if (r.metodo == "Cramer + Gauss-Jordan") jordan[r.n].push_back(r.operacoes);
    }

    std::map<int, std::pair<double, double>> pontos;
    double maxOps = 0.0;
    for (const auto& item : gauss) {
        double soma = 0.0;
        for (double valor : item.second) soma += valor;
        pontos[item.first].first = soma / item.second.size();
        maxOps = std::max(maxOps, pontos[item.first].first);
    }
    for (const auto& item : jordan) {
        double soma = 0.0;
        for (double valor : item.second) soma += valor;
        pontos[item.first].second = soma / item.second.size();
        maxOps = std::max(maxOps, pontos[item.first].second);
    }
    const double passoY = maxOps > 0.0 ? std::pow(10.0, std::floor(std::log10(maxOps / 5.0))) : 1.0;
    const double escalaY = maxOps > 0.0 ? std::ceil(maxOps / (passoY * 5.0)) * passoY * 5.0 : 1.0;

    std::ostringstream svg;
    iniciarSvg(svg, W, H, "Operacoes aritmeticas por dimensao");
    svg << "<text class=\"rotulo\" x=\"" << W / 2 << "\" y=\"" << H - 24
        << "\" text-anchor=\"middle\">Dimensao do sistema n (casos aleatorios)</text>\n"
        << "<text class=\"rotulo\" transform=\"translate(25 " << H / 2
        << ") rotate(-90)\" text-anchor=\"middle\">Operacoes aritmeticas</text>\n";

    for (int tick = 0; tick <= 5; ++tick) {
        const double y = T + plotH * tick / 5.0;
        const double valor = escalaY * (5 - tick) / 5.0;
        svg << "<line class=\"grade\" x1=\"" << L << "\" y1=\"" << y << "\" x2=\"" << L + plotW
            << "\" y2=\"" << y << "\"/><text class=\"rotulo\" x=\"" << L - 12 << "\" y=\"" << y + 5
            << "\" text-anchor=\"end\">" << formato(valor) << "</text>\n";
    }

    const int minN = pontos.empty() ? 0 : pontos.begin()->first;
    const int maxN = pontos.empty() ? 1 : pontos.rbegin()->first;
    const auto px = [&](int n) {
        return L + (maxN == minN ? 0.5 : static_cast<double>(n - minN) / (maxN - minN)) * plotW;
    };
    const auto py = [&](double valor) { return T + plotH * (1.0 - valor / escalaY); };
    svg << "<line class=\"eixo\" x1=\"" << L << "\" y1=\"" << T + plotH << "\" x2=\""
        << L + plotW << "\" y2=\"" << T + plotH << "\"/><line class=\"eixo\" x1=\"" << L
        << "\" y1=\"" << T << "\" x2=\"" << L << "\" y2=\"" << T + plotH << "\"/>\n";

    for (const auto& ponto : pontos) {
        svg << "<text class=\"rotulo\" x=\"" << px(ponto.first) << "\" y=\"" << T + plotH + 24
            << "\" text-anchor=\"middle\">" << ponto.first << "</text>\n";
    }
    const auto desenharSerie = [&](bool usarGauss, const std::string& cor) {
        for (const auto& ponto : pontos) {
            const double valor = usarGauss ? ponto.second.first : ponto.second.second;
            const bool existe = usarGauss ? gauss.count(ponto.first) != 0 : jordan.count(ponto.first) != 0;
            if (!existe) continue;
            svg << "<circle cx=\"" << px(ponto.first) << "\" cy=\"" << py(valor)
                << "\" r=\"5\" fill=\"" << cor << "\"/>\n";
        }
        svg << "<polyline fill=\"none\" stroke=\"" << cor << "\" stroke-width=\"3\" points=\"";
        bool primeiroPonto = true;
        for (const auto& ponto : pontos) {
            const bool existe = usarGauss ? gauss.count(ponto.first) != 0 : jordan.count(ponto.first) != 0;
            if (!existe) continue;
            const double valor = usarGauss ? ponto.second.first : ponto.second.second;
            if (!primeiroPonto) svg << ' ';
            svg << px(ponto.first) << ',' << py(valor);
            primeiroPonto = false;
        }
        svg << "\"/>\n";
    };
    desenharSerie(true, "#167d9a");
    desenharSerie(false, "#e07a26");
    svg << "<line x1=\"400\" y1=\"64\" x2=\"430\" y2=\"64\" stroke=\"#167d9a\" stroke-width=\"3\"/>"
        << "<text class=\"rotulo\" x=\"437\" y=\"69\">Cramer + Gauss</text>"
        << "<line x1=\"625\" y1=\"64\" x2=\"655\" y2=\"64\" stroke=\"#e07a26\" stroke-width=\"3\"/>"
        << "<text class=\"rotulo\" x=\"662\" y=\"69\">Cramer + Gauss-Jordan</text>\n";
    fecharSvg(svg);
    return svg.str();
}

std::string graficoCustoErro(const std::vector<Registro>& dados) {
    constexpr int W = 1000, H = 650;
    constexpr double L = 110, R = 50, T = 85, B = 105;
    constexpr int MIN_LOG_ERRO = -20;
    const double plotW = W - L - R, plotH = H - T - B;
    double maxOps = 1.0, maxErro = 1e-20;
    for (const Registro& r : dados) {
        if (!r.sucesso) continue;
        maxOps = std::max(maxOps, r.operacoes);
        if (r.temErro) maxErro = std::max(maxErro, r.erro);
    }
    const int maxLogOps = std::max(1, static_cast<int>(std::ceil(std::log10(maxOps))));
    const int maxLogErro = std::max(MIN_LOG_ERRO + 1,
                                    static_cast<int>(std::ceil(std::log10(std::max(maxErro, 1e-19)))));
    const auto px = [&](double operacoes) {
        return L + (std::log10(std::max(1.0, operacoes)) / maxLogOps) * plotW;
    };
    const auto py = [&](double erro) {
        const double logErro = std::max<double>(MIN_LOG_ERRO, std::log10(std::max(erro, 1e-20)));
        return T + (maxLogErro - logErro) / (maxLogErro - MIN_LOG_ERRO) * plotH;
    };

    std::ostringstream svg;
    iniciarSvg(svg, W, H, "Custo computacional versus erro numerico");
    svg << "<text class=\"rotulo\" x=\"" << W / 2 << "\" y=\"" << H - 24
        << "\" text-anchor=\"middle\">Operacoes aritmeticas (escala logaritmica)</text>\n"
        << "<text class=\"rotulo\" transform=\"translate(28 " << H / 2
        << ") rotate(-90)\" text-anchor=\"middle\">Erro maximo contra a referencia</text>\n";

    for (int exp = 0; exp <= maxLogOps; ++exp) {
        const double x = L + static_cast<double>(exp) / maxLogOps * plotW;
        svg << "<line class=\"grade\" x1=\"" << x << "\" y1=\"" << T << "\" x2=\"" << x
            << "\" y2=\"" << T + plotH << "\"/><text class=\"rotulo\" x=\"" << x << "\" y=\""
            << T + plotH + 24 << "\" text-anchor=\"middle\">10^" << exp << "</text>\n";
    }
    for (int exp = MIN_LOG_ERRO; exp <= maxLogErro; exp += 2) {
        const double y = py(std::pow(10.0, exp));
        svg << "<line class=\"grade\" x1=\"" << L << "\" y1=\"" << y << "\" x2=\"" << L + plotW
            << "\" y2=\"" << y << "\"/><text class=\"rotulo\" x=\"" << L - 12 << "\" y=\"" << y + 5
            << "\" text-anchor=\"end\">10^" << exp << "</text>\n";
    }
    svg << "<line class=\"eixo\" x1=\"" << L << "\" y1=\"" << T + plotH << "\" x2=\""
        << L + plotW << "\" y2=\"" << T + plotH << "\"/><line class=\"eixo\" x1=\"" << L
        << "\" y1=\"" << T << "\" x2=\"" << L << "\" y2=\"" << T + plotH << "\"/>\n";

    for (const Registro& r : dados) {
        if (!r.sucesso || !r.temErro) continue;
        const std::string cor = r.metodo == "Cramer + Gauss" ? "#167d9a" : "#e07a26";
        svg << "<circle cx=\"" << px(r.operacoes) << "\" cy=\"" << py(r.erro)
            << "\" r=\"5\" fill=\"" << cor << "\" opacity=\"0.8\"/>\n";
    }
    svg << "<circle cx=\"620\" cy=\"62\" r=\"5\" fill=\"#167d9a\"/><text class=\"rotulo\" x=\"632\" y=\"67\">Cramer + Gauss</text>"
        << "<circle cx=\"785\" cy=\"62\" r=\"5\" fill=\"#e07a26\"/><text class=\"rotulo\" x=\"797\" y=\"67\">Cramer + Gauss-Jordan</text>"
        << "<text class=\"nota\" x=\"" << L << "\" y=\"" << H - 48
        << "\">Erros iguais a zero sao posicionados no limite inferior (10^-20); sistemas singulares nao entram no grafico.</text>\n";
    fecharSvg(svg);
    return svg.str();
}

std::string graficoAmplitudes(const std::vector<Registro>& dados) {
    std::map<std::string, Registro> porCaso;
    for (const Registro& r : dados) {
        if (!r.sucesso || !r.temAmplitude) continue;
        auto atual = porCaso.find(r.caso);
        if (atual == porCaso.end() || r.metodo == "Cramer + Gauss") porCaso[r.caso] = r;
    }
    std::vector<Registro> casos;
    for (const auto& item : porCaso) casos.push_back(item.second);
    std::sort(casos.begin(), casos.end(), [](const Registro& a, const Registro& b) {
        return a.amplitudeMaxima > b.amplitudeMaxima;
    });

    constexpr int W = 1050;
    const int rowHeight = 28;
    const int H = std::max(300, 125 + static_cast<int>(casos.size()) * rowHeight);
    constexpr double L = 220, R = 55, T = 75, B = 65;
    const double plotW = W - L - R;
    double maxAmplitude = 3.0;
    for (const Registro& r : casos) maxAmplitude = std::max(maxAmplitude, r.amplitudeMaxima);
    const double escalaX = std::ceil(maxAmplitude * 1.15);
    const auto px = [&](double valor) { return L + valor / escalaX * plotW; };

    std::ostringstream svg;
    iniciarSvg(svg, W, H, "Amplitude maxima por caso");
    svg << "<text class=\"rotulo\" x=\"" << L + plotW / 2 << "\" y=\"" << H - 20
        << "\" text-anchor=\"middle\">Amplitude maxima |a*d_i| (cm)</text>\n";
    for (int tick = 0; tick <= static_cast<int>(escalaX); ++tick) {
        const double x = px(tick);
        svg << "<line class=\"grade\" x1=\"" << x << "\" y1=\"" << T - 8 << "\" x2=\"" << x
            << "\" y2=\"" << H - B << "\"/><text class=\"rotulo\" x=\"" << x << "\" y=\""
            << H - B + 22 << "\" text-anchor=\"middle\">" << tick << "</text>\n";
    }
    const double thresholdX = px(3.0);
    svg << "<line x1=\"" << thresholdX << "\" y1=\"" << T - 10 << "\" x2=\"" << thresholdX
        << "\" y2=\"" << H - B << "\" stroke=\"#b3261e\" stroke-width=\"2.5\" stroke-dasharray=\"7 5\"/>"
        << "<text x=\"" << thresholdX + 8 << "\" y=\"" << T - 14
        << "\" font-size=\"13\" fill=\"#b3261e\">limite 3 cm</text>\n";
    for (std::size_t i = 0; i < casos.size(); ++i) {
        const Registro& r = casos[i];
        const double y = T + i * rowHeight;
        const std::string cor = r.amplitudeMaxima > 3.0 ? "#c43c35" : "#378b72";
        svg << "<text class=\"rotulo\" x=\"" << L - 12 << "\" y=\"" << y + 17
            << "\" text-anchor=\"end\">" << escaparXml(r.caso) << "</text>"
            << "<rect x=\"" << L << "\" y=\"" << y << "\" width=\"" << std::max(0.0, r.amplitudeMaxima / escalaX * plotW)
            << "\" height=\"19\" rx=\"3\" fill=\"" << cor << "\"><title>"
            << escaparXml(r.caso + ": " + formato(r.amplitudeMaxima, 6) + " cm")
            << "</title></rect><text class=\"nota\" x=\"" << px(r.amplitudeMaxima) + 7 << "\" y=\""
            << y + 15 << "\">" << formato(r.amplitudeMaxima, 3) << "</text>\n";
    }
    fecharSvg(svg);
    return svg.str();
}

} // namespace

bool gerarGraficosSvg(const std::string& caminhoCsv,
                      const std::string& pastaSaida,
                      std::string& erro) {
    std::ifstream arquivo(caminhoCsv);
    if (!arquivo) {
        erro = "Nao foi possivel abrir '" + caminhoCsv + "'. Gere primeiro o resultados.csv pela opcao 8.";
        return false;
    }

    std::string linha;
    if (!std::getline(arquivo, linha)) {
        erro = "O CSV esta vazio.";
        return false;
    }
    const std::vector<std::string> cabecalho = separarCsv(linha);
    std::unordered_map<std::string, std::size_t> coluna;
    for (std::size_t i = 0; i < cabecalho.size(); ++i) coluna[cabecalho[i]] = i;
    const auto indice = [&](const std::string& nome) -> std::size_t {
        const auto it = coluna.find(nome);
        return it == coluna.end() ? cabecalho.size() : it->second;
    };
    const std::size_t iCaso = indice("caso"), iMetodo = indice("metodo"), iN = indice("n");
    const std::size_t iOperacoes = indice("operacoes"), iErro = indice("erro_ref_max");
    const std::size_t iAmplitude = indice("max_amplitude"), iSucesso = indice("sucesso");
    if (iCaso == cabecalho.size() || iMetodo == cabecalho.size() || iN == cabecalho.size() ||
        iOperacoes == cabecalho.size() || iErro == cabecalho.size() ||
        iAmplitude == cabecalho.size() || iSucesso == cabecalho.size()) {
        erro = "O CSV nao contem todas as colunas necessarias para gerar os graficos.";
        return false;
    }

    std::map<std::pair<std::string, std::string>, Registro> agrupados;
    while (std::getline(arquivo, linha)) {
        if (linha.empty()) continue;
        const std::vector<std::string> campos = separarCsv(linha);
        const std::size_t maiorIndice = std::max({iCaso, iMetodo, iN, iOperacoes, iErro, iAmplitude, iSucesso});
        if (campos.size() <= maiorIndice) continue;

        Registro r;
        r.caso = campos[iCaso];
        r.metodo = campos[iMetodo];
        double valor = 0.0;
        if (!numero(campos[iN], valor) || valor < 1.0) continue;
        r.n = static_cast<int>(valor);
        if (!numero(campos[iOperacoes], r.operacoes)) continue;
        r.sucesso = campos[iSucesso] == "1";
        r.temErro = numero(campos[iErro], r.erro);
        r.temAmplitude = numero(campos[iAmplitude], r.amplitudeMaxima);

        const auto chave = std::make_pair(r.caso, r.metodo);
        auto inserido = agrupados.emplace(chave, r);
        // As métricas por método/caso se repetem uma vez por incógnita no CSV.
        // Atribuições posteriores apenas completam eventual valor vazio da primeira linha.
        if (!inserido.second) {
            Registro& existente = inserido.first->second;
            if (!existente.temErro && r.temErro) { existente.erro = r.erro; existente.temErro = true; }
            if (!existente.temAmplitude && r.temAmplitude) {
                existente.amplitudeMaxima = r.amplitudeMaxima;
                existente.temAmplitude = true;
            }
        }
    }
    if (agrupados.empty()) {
        erro = "O CSV nao contem linhas de resultados validas.";
        return false;
    }

    std::vector<Registro> dados;
    for (const auto& item : agrupados) dados.push_back(item.second);
    const bool temCasosAleatorios = std::any_of(dados.begin(), dados.end(), [](const Registro& r) {
        return r.caso.rfind("aleatorio_n", 0) == 0 && r.sucesso;
    });
    if (!temCasosAleatorios) {
        erro = "O CSV nao contem casos aleatorios necessarios para o grafico de operacoes por dimensao.";
        return false;
    }
    std::map<std::string, Registro> casoFisico;
    for (const Registro& r : dados) {
        if (!r.sucesso || !r.temAmplitude) continue;
        const auto atual = casoFisico.find(r.caso);
        if (atual == casoFisico.end() || r.metodo == "Cramer + Gauss") casoFisico[r.caso] = r;
    }
    if (casoFisico.empty()) {
        erro = "Nao ha resultados bem-sucedidos com amplitude para o terceiro grafico.";
        return false;
    }

    try {
        const std::filesystem::path pasta(pastaSaida);
        std::filesystem::create_directories(pasta);
        if (!gravar(pasta / "operacoes_por_dimensao.svg", graficoOperacoes(dados), erro) ||
            !gravar(pasta / "custo_vs_erro.svg", graficoCustoErro(dados), erro) ||
            !gravar(pasta / "amplitude_maxima.svg", graficoAmplitudes(dados), erro)) {
            return false;
        }
    } catch (const std::filesystem::filesystem_error& e) {
        erro = std::string("Falha ao preparar a pasta dos graficos: ") + e.what();
        return false;
    }
    return true;
}
