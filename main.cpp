// main.cpp - Tema 3: amplitudes de pendulos (Cramer + Gauss / Gauss-Jordan).
// Uso:
//   ./pendulos                 -> menu interativo
//   ./pendulos entrada.txt     -> le o arquivo e resolve com os dois metodos
#include <iostream>
#include <cstdlib>
#include <string>

#include "Interface.h"
#include "InterfaceMetodo.h"
#include "repositories/Database.h"
#include "repositories/TestadorExemplos.h"

int main(int argc, char* argv[]) {
    const bool inicializarBanco = argc == 2 && std::string(argv[1]) == "--init-db";
    const bool testarExemplos = argc == 3 && std::string(argv[1]) == "--test-exemplos";
    if (inicializarBanco || testarExemplos) {
        int repeticoes = 0;
        if (testarExemplos) {
            char* fim = nullptr;
            const long valor = std::strtol(argv[2], &fim, 10);
            if (fim == argv[2] || *fim != '\0' || valor <= 0 || valor > 100000) {
                std::cerr << "Informe um numero de repeticoes entre 1 e 100000.\n";
                return 1;
            }
            repeticoes = static_cast<int>(valor);
        }
        Database database;
        std::string erro;
        if (!database.conectar("database/trabalho.db",
                               "database/init.sql",
                               "database/metodos.sql",
                               "database/exemplos_sistemas.sql",
                               erro)) {
            std::cerr << "Erro ao inicializar o banco: " << erro << "\n";
            return 1;
        }

        if (testarExemplos && !executarTestesExemplos(database.conexao(), repeticoes, erro)) {
            std::cerr << "Erro ao executar exemplos: " << erro << "\n";
            return 1;
        }

        if (!testarExemplos) {
            std::cout << "Banco, tabelas e sistemas de exemplo inicializados em database/trabalho.db.\n";
        }
        return 0;
    }

    if (argc > 1) {
        Sistema s;
        std::string erro;
        if (!lerArquivo(argv[1], s, erro)) {
            std::cerr << "Erro: " << erro << "\n";
            return 1;
        }
        imprimirSistema(s);
        executarAmbos(s);
        return 0;
    }
    executarMenu();
    return 0;
}
