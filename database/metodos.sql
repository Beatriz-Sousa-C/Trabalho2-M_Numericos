INSERT INTO metodos (id, nome)
VALUES (1, 'Cramer + Gauss')
ON CONFLICT(id) DO UPDATE SET nome = excluded.nome;

INSERT INTO metodos (id, nome)
VALUES (2, 'Cramer + Gauss-Jordan')
ON CONFLICT(id) DO UPDATE SET nome = excluded.nome;
