-- Exemplos para exercitar os metodos diretos atuais (Cramer com eliminacao)
-- e, futuramente, comparar com metodos iterativos.
-- matrizes e vetores sao armazenados como JSON em texto.
-- IDs fixos e UPSERT tornam este script seguro para executar mais de uma vez.

BEGIN;

-- 1001: pequeno, denso e bem condicionado; solucao conhecida: [1, 1, 1].
INSERT INTO sistemas (id, n, a, matriz_c, vetor_v)
VALUES (1001, 3, 1.0,
        '[[10,1,1],[1,10,1],[1,1,10]]',
        '[12,12,12]')
ON CONFLICT(id) DO UPDATE SET
    n = excluded.n, a = excluded.a,
    matriz_c = excluded.matriz_c, vetor_v = excluded.vetor_v;

-- 1002: pequeno e nao singular, mas C[0][0] = 0; testa pivotamento.
-- Solucao conhecida: [1, 2].
INSERT INTO sistemas (id, n, a, matriz_c, vetor_v)
VALUES (1002, 2, 1.0,
        '[[0,2],[1,3]]',
        '[4,7]')
ON CONFLICT(id) DO UPDATE SET
    n = excluded.n, a = excluded.a,
    matriz_c = excluded.matriz_c, vetor_v = excluded.vetor_v;

-- 1003: sistema pequeno, denso e diagonalmente dominante; solucao [1,1,1,1].
INSERT INTO sistemas (id, n, a, matriz_c, vetor_v)
VALUES (1003, 4, 1.0,
        '[[10,1,1,1],[1,10,1,1],[1,1,10,1],[1,1,1,10]]',
        '[13,13,13,13]')
ON CONFLICT(id) DO UPDATE SET
    n = excluded.n, a = excluded.a,
    matriz_c = excluded.matriz_c, vetor_v = excluded.vetor_v;

-- 1004: matriz esparsa tridiagonal, estritamente diagonalmente dominante.
-- Boa candidata para iterativos que aproveitem esparsidade; solucao: vetor de 10 uns.
INSERT INTO sistemas (id, n, a, matriz_c, vetor_v)
VALUES (1004, 10, 1.0,
        '[[4,-1,0,0,0,0,0,0,0,0],[-1,4,-1,0,0,0,0,0,0,0],[0,-1,4,-1,0,0,0,0,0,0],[0,0,-1,4,-1,0,0,0,0,0],[0,0,0,-1,4,-1,0,0,0,0],[0,0,0,0,-1,4,-1,0,0,0],[0,0,0,0,0,-1,4,-1,0,0],[0,0,0,0,0,0,-1,4,-1,0],[0,0,0,0,0,0,0,-1,4,-1],[0,0,0,0,0,0,0,0,-1,4]]',
        '[3,2,2,2,2,2,2,2,2,3]')
ON CONFLICT(id) DO UPDATE SET
    n = excluded.n, a = excluded.a,
    matriz_c = excluded.matriz_c, vetor_v = excluded.vetor_v;

-- 1005: matriz esparsa tridiagonal, diagonal dominante por margem pequena.
-- Ilustra convergencia iterativa potencialmente mais lenta; solucao: vetor de 10 uns.
INSERT INTO sistemas (id, n, a, matriz_c, vetor_v)
VALUES (1005, 10, 1.0,
        '[[2.1,-1,0,0,0,0,0,0,0,0],[-1,2.1,-1,0,0,0,0,0,0,0],[0,-1,2.1,-1,0,0,0,0,0,0],[0,0,-1,2.1,-1,0,0,0,0,0],[0,0,0,-1,2.1,-1,0,0,0,0],[0,0,0,0,-1,2.1,-1,0,0,0],[0,0,0,0,0,-1,2.1,-1,0,0],[0,0,0,0,0,0,-1,2.1,-1,0],[0,0,0,0,0,0,0,-1,2.1,-1],[0,0,0,0,0,0,0,0,-1,2.1]]',
        '[1.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1,0.1,1.1]')
ON CONFLICT(id) DO UPDATE SET
    n = excluded.n, a = excluded.a,
    matriz_c = excluded.matriz_c, vetor_v = excluded.vetor_v;

-- 1006: singular (linha 2 = 2 * linha 1); Cramer deve detectar ausencia
-- de solucao unica e a execucao nao deve ser registrada como sucesso.
INSERT INTO sistemas (id, n, a, matriz_c, vetor_v)
VALUES (1006, 3, 1.0,
        '[[1,2,3],[2,4,6],[1,1,1]]',
        '[1,2,1]')
ON CONFLICT(id) DO UPDATE SET
    n = excluded.n, a = excluded.a,
    matriz_c = excluded.matriz_c, vetor_v = excluded.vetor_v;

COMMIT;
