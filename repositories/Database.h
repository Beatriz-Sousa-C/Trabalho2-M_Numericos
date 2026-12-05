#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

#include <string>

class Database {
public:
    Database() = default;
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    // Abre ou cria o arquivo do banco e executa o schema SQL.
    bool conectar(const std::string& caminhoBanco,
                  const std::string& caminhoSchema,
                  std::string& erro);

    // Disponibiliza a conexão para os repositórios que farão consultas e inserções.
    sqlite3* conexao() const;

private:
    sqlite3* db_ = nullptr;

    bool executarSQL(const std::string& sql, std::string& erro) const;
};

#endif // DATABASE_H
