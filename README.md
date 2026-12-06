# Tema 3 - Amplitudes de pêndulos (Regra de Cramer)

Programa em C++17 que resolve `C d = v` pela regra de Cramer (determinantes por **Gauss** e
**Gauss-Jordan**) e também pelos métodos diretos de Gauss e Gauss-Jordan, sem Cramer. Verifica
se alguma amplitude `a*d_i` passa de 3 cm (o pêndulo poderia romper).

## Compilar e executar (Linux)

```
make                              # gera ./pendulos (executável estático)
./pendulos                        # menu interativo
./pendulos exemplos/padrao.txt    # lê arquivo e resolve com os dois métodos
make test_exemplos                # executa 30 repetições e grava no SQLite
make test_exemplos REPETICOES=100 # escolhe a quantidade de repetições
make zip                          # gera trabalho2_tema3.zip para entrega
```

No menu interativo, a opção **8** executa os casos de teste e grava `resultados.csv`. Em seguida,
a opção **9** lê esse CSV e gera três gráficos SVG na pasta `imagem/`: operações por dimensão,
custo versus erro numérico e amplitude máxima por caso. Executar a opção 9 novamente substitui
os três arquivos SVG anteriores. Os gráficos são produzidos diretamente em C++17, sem dependência
de Python ou de bibliotecas externas de plotagem.

O comando `make test_exemplos` inicializa o banco e os exemplos se necessário, executa cada sistema
cadastrado pelos quatro métodos e acrescenta os tempos à tabela `execucoes`. Cada chamada adiciona
novas observações. Para consultar as medianas por sistema, método e status, execute
`database/mediana_execucoes.sql` no banco `database/trabalho.db`.

## Formato do arquivo de entrada

```
# comentários começam com '#'
n
a
C   (n*n números, linha a linha)
v   (n números)
```

Vírgula decimal (`2,5`) também é aceita.

## Arquitetura

```
main.cpp                    ponto de entrada (menu ou modo arquivo)
Models/
  constantes.h              LIMITE_AMPLITUDE (3 cm) e N_MAX                 (P1)
  Estruturas.h              Matriz, Vetor, Sistema, Resultado               (P1)
  InterfaceMetodo.h         contrato: reúne os headers dos métodos          (P1)
  Gauss.h / Gauss.cpp                 detGauss                              (P2)
  GaussJordan.h / .cpp                detGaussJordan                        (P3)
  Cramer.h / Cramer.cpp               resolverCramer                        (P4)
  SolucaoDireta.h / .cpp              Gauss e Gauss-Jordan sem Cramer
  teste.cpp                 casos de teste e resultados.csv                 (P5)
  _Placeholders.cpp         versões provisórias - APAGAR quando P2/P3/P4 publicarem
Views/
  Interface.h/.cpp          leitura, validação, impressão e menu            (P1)
  Quadros.h/.cpp            quadros-resposta a partir de resultados.csv     (P6)
  Graficos.h/.cpp           gráficos a partir de resultados.csv             (P6)
exemplos/                   entradas de teste (padrão, rompe, singular, inválido)
Makefile                    build estático
```

## Contrato entre os papéis

- `detGauss` e `detGaussJordan` têm a **mesma assinatura** (`FuncaoDet`, em `Cramer.h`):
  recebem a matriz (sem alterá-la), **somam** ao contador `operacoes` e sinalizam `singular`.
- `resolverCramer(s, det, nome)` recebe a função de determinante e devolve um `Resultado`
  completo (`d`, `amplitude`, `maxAmplitude`, `rompe`, `residuo`, `operacoes`, `detC`).
- Cada pessoa troca só a sua função: ao terminar, apaga a versão provisória correspondente
  de `Models/_Placeholders.cpp` (senão há erro de "multiple definition").
- P5 e P6 só precisam de `Estruturas.h` e `InterfaceMetodo.h`.
