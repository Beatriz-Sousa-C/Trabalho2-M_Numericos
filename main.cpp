// main.cpp - Tema 3: amplitudes de pendulos (Cramer + Gauss / Gauss-Jordan).
// Uso:
//   ./pendulos                 -> menu interativo
//   ./pendulos entrada.txt     -> le o arquivo e resolve com os dois metodos
#include <iostream>
#include <string>

#include "Interface.h"
#include "InterfaceMetodo.h"

int main(int argc, char* argv[]) {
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
