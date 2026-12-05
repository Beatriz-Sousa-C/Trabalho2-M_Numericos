#ifndef TESTADOR_EXEMPLOS_H
#define TESTADOR_EXEMPLOS_H

#include <sqlite3.h>

#include <string>

// Resolve todos os sistemas cadastrados e grava uma execucao por metodo/sistema.
bool executarTestesExemplos(sqlite3* db, int repeticoes, std::string& erro);

#endif // TESTADOR_EXEMPLOS_H
