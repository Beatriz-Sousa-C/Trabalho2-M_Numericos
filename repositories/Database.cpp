#include "Database.h"

#include <filesystem>
#include <fstream>
#include <sstream>

Database::~Database() {
    if (db_ != nullptr) {
        sqlite3_close(db_);
    }
}

bool Database::conectar(const std::string& caminhoBanco,
                        const std::string& caminhoSchema,
                        std::string& erro) {
    if (db_ != nullptr) {
        erro = "A conexao com o banco ja foi aberta.";
        return false;
    }

    try {
        const std::filesystem::path arquivoBanco(caminhoBanco);
        if (arquivoBanco.has_parent_path()) {
            std::filesystem::create_directories(arquivoBanco.parent_path());
        }
    } catch (const std::filesystem::filesystem_error& e) {
        erro = "Nao foi possivel criar a pasta do banco: ";
        erro += e.what();
        return false;
    }

    const int codigoAbertura = sqlite3_open(caminhoBanco.c_str(), &db_);
    if (codigoAbertura != SQLITE_OK) {
        erro = db_ != nullptr ? sqlite3_errmsg(db_) : "Erro ao abrir o banco SQLite.";
        if (db_ != nullptr) {
            sqlite3_close(db_);
            db_ = nullptr;
        }
        return false;
    }

    if (!executarSQL("PRAGMA foreign_keys = ON;", erro)) {
        return false;
    }

    std::ifstream arquivoSchema(caminhoSchema);
    if (!arquivoSchema) {
        erro = "Nao foi possivel abrir o arquivo SQL: " + caminhoSchema;
        return false;
    }

    std::ostringstream conteudoSchema;
    conteudoSchema << arquivoSchema.rdbuf();
    if (arquivoSchema.bad()) {
        erro = "Falha ao ler o arquivo SQL: " + caminhoSchema;
        return false;
    }

    return executarSQL(conteudoSchema.str(), erro);
}

sqlite3* Database::conexao() const {
    return db_;
}

bool Database::executarSQL(const std::string& sql, std::string& erro) const {
    char* mensagemSQLite = nullptr;
    const int codigo = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &mensagemSQLite);

    if (codigo != SQLITE_OK) {
        erro = mensagemSQLite != nullptr ? mensagemSQLite : sqlite3_errmsg(db_);
        sqlite3_free(mensagemSQLite);
        return false;
    }

    sqlite3_free(mensagemSQLite);
    return true;
}
