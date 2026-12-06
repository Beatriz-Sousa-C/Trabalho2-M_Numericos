-- Sistemas de exemplo nao singulares, adequados para resolver e comparar
-- o desempenho dos metodos atuais.
-- matrizes e vetores sao armazenados como JSON em texto.
-- IDs fixos e UPSERT tornam este script seguro para executar mais de uma vez.

BEGIN;

-- Migra o antigo exemplo singular (id 1006): remove seu historico apenas se
-- a matriz ainda for exatamente a do exemplo singular que este projeto inseria.
DELETE FROM execucoes
WHERE sistema_id = 1006
  AND EXISTS (
      SELECT 1
      FROM sistemas
      WHERE id = 1006
        AND matriz_c = '[[1,2,3],[2,4,6],[1,1,1]]'
  );

-- 1001: sistema padrao original do enunciado (tambem usado no menu e em padrao.txt).
-- n=3, a=1, diagonal 10, demais coeficientes 1, v=[12,12,12]; solucao [1,1,1].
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

-- 1006: sistema denso 8x8, bem condicionado; solucao conhecida [1,2,3,4,5,6,7,8].
INSERT INTO sistemas (id, n, a, matriz_c, vetor_v)
VALUES (1006, 8, 1.0,
        '[[12,1,1,1,1,1,1,1],[1,12,1,1,1,1,1,1],[1,1,12,1,1,1,1,1],[1,1,1,12,1,1,1,1],[1,1,1,1,12,1,1,1],[1,1,1,1,1,12,1,1],[1,1,1,1,1,1,12,1],[1,1,1,1,1,1,1,12]]',
        '[47,58,69,80,91,102,113,124]')
ON CONFLICT(id) DO UPDATE SET
    n = excluded.n, a = excluded.a,
    matriz_c = excluded.matriz_c, vetor_v = excluded.vetor_v;

COMMIT;
