#ifndef GRAFICOS_H
#define GRAFICOS_H

#include <string>

// Le resultados.csv e grava tres graficos SVG na pasta indicada.
// Os arquivos existentes com os mesmos nomes sao substituidos.
bool gerarGraficosSvg(const std::string& caminhoCsv,
                      const std::string& pastaSaida,
                      std::string& erro);

#endif // GRAFICOS_H
