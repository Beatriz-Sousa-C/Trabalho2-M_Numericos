CREATE TABLE IF NOT EXISTS metodos(
    id INTEGER PRIMARY KEY,
    nome TEXT NOT NULL UNIQUE
);

CREATE TABLE IF NOT EXISTS sistemas(
    id INTEGER PRIMARY KEY,
    n INTEGER NOT NULL,
    a REAL NOT NULL,
    matriz_c TEXT NOT NULL,
    vetor_v TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS execucoes(
    id          INTEGER PRIMARY KEY,
    metodo_id   INTEGER NOT NULL REFERENCES metodos(id),
    sistema_id  INTEGER NOT NULL REFERENCES sistemas(id),
    deslocamentos TEXT,
    residuo     REAL,
    erro_relativo REAL,
    tempo_ns    INTEGER,
    operacoes   INTEGER,
    sucesso     INTEGER NOT NULL CHECK (sucesso IN (0, 1)),
    mensagem    TEXT
);