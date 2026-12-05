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

    // Abre ou cria o banco, executa o schema e cadastra os metodos iniciais.
    bool conectar(const std::string& caminhoBanco,
                  const std::string& caminhoSchema,
                  const std::string& caminhoMetodos,
                  const std::string& caminhoExemplos,
                  std::string& erro);

    // Disponibiliza a conexão para os repositórios que farão consultas e inserções.
    sqlite3* conexao() const;

private:
    sqlite3* db_ = nullptr;

    bool executarArquivoSQL(const std::string& caminho, std::string& erro) const;
    bool executarSQL(const std::string& sql, std::string& erro) const;
};

#endif // DATABASE_H
