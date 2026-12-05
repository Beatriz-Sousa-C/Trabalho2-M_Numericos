// main.cpp - Tema 3: amplitudes de pendulos (Cramer + Gauss / Gauss-Jordan).
// Uso:
//   ./pendulos                 -> menu interativo
//   ./pendulos entrada.txt     -> le o arquivo e resolve com os dois metodos
#include <iostream>
#include <string>

#include "Interface.h"
#include "InterfaceMetodo.h"
#include "repositories/Database.h"

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--init-db") {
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

        std::cout << "Banco, tabelas e sistemas de exemplo inicializados em database/trabalho.db.\n";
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
