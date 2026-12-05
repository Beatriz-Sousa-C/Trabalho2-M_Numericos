-- Mediana do tempo por sistema, metodo e status.
-- A consulta considera todos os registros atualmente em execucoes.
-- Para comparar somente execucoes validas, filtre sucesso = 1 no CTE tempos.

WITH tempos AS (
    SELECT
        e.sistema_id,
        e.metodo_id,
        m.nome AS metodo,
        e.sucesso,
        e.tempo_ns,
        ROW_NUMBER() OVER (
            PARTITION BY e.sistema_id, e.metodo_id, e.sucesso
            ORDER BY e.tempo_ns
        ) AS posicao,
        COUNT(*) OVER (
            PARTITION BY e.sistema_id, e.metodo_id, e.sucesso
        ) AS quantidade
    FROM execucoes AS e
    JOIN metodos AS m ON m.id = e.metodo_id
    WHERE e.tempo_ns IS NOT NULL
),
medianas AS (
    SELECT
        sistema_id,
        metodo_id,
        metodo,
        sucesso,
        AVG(tempo_ns) AS mediana_ns
    FROM tempos
    WHERE posicao IN ((quantidade + 1) / 2, (quantidade + 2) / 2)
    GROUP BY sistema_id, metodo_id, metodo, sucesso
)
SELECT
    sistema_id,
    metodo_id,
    metodo,
    CASE sucesso WHEN 1 THEN 'sucesso' ELSE 'falha' END AS status,
    mediana_ns
FROM medianas
ORDER BY sistema_id, metodo_id, sucesso DESC;
