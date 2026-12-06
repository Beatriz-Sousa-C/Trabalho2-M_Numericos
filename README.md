# Trabalho 2 de Métodos Numéricos I — Tema 3: Amplitudes de pêndulos

Programa em C++17 (Linux) que calcula os deslocamentos `d` de `n` pêndulos a partir do sistema
linear `C·d = v`, pela **regra de Cramer**, e verifica se alguma amplitude `a·d_i` passa de
**3 cm** (limite a partir do qual o pêndulo pode romper).

Os determinantes da regra de Cramer, `d_i = det(C_i) / det(C)`, são calculados de duas formas:

- **Cramer + Gauss**: determinante por eliminação de Gauss (item a do enunciado);
- **Cramer + Gauss-Jordan**: determinante por eliminação de Gauss-Jordan (item b do enunciado).

Para comparação de desempenho, o projeto também tem **Gauss direto** e **Gauss-Jordan direto**,
que resolvem `C·d = v` sem a regra de Cramer. Eles são usados apenas no benchmark (ver abaixo).

UFC — Métodos Numéricos I — Prof. Joaquim Bento.
Equipe: Arthur Rodrigues, Beatriz Sousa, Isabella Lelis, Iuri Castro, Lara Macêdo e Thayná Guimarães.

---

## Requisitos do enunciado e onde estão

| Item | Requisito | Onde está |
|---|---|---|
| a | Calcular `d` pelo método de Gauss | `Models/Gauss.cpp` (`detGauss`), usado por `resolverCramer` |
| b | Calcular `d` pelo método de Gauss-Jordan | `Models/GaussJordan.cpp` (`detGaussJordan`), mesma assinatura |
| c | Calibrar com `a = 1`, `[C]` e `{v}` do enunciado | menu, opção 1, ou `exemplos/padrao.txt` |
| d | Quadro-resposta de cada método, variando `[C]` e `{v}` | quadro-resposta impresso na tela (`Views/Interface.cpp`) e casos de teste (`Models/teste.cpp`, gravados em `resultados.csv`) |
| e | Analisar o que acontece com os pêndulos | alerta de ruptura (`|a·d_i| > 3 cm`), valor crítico `a_crit` e gráficos SVG |

**Entrada:** `n` (número de pêndulos), parâmetro `a`, matriz `C` (n×n) e vetor `v` (n termos).
**Saída:** deslocamentos `d_1, …, d_n` e amplitudes `a·d_1, …, a·d_n`, com a situação de cada pêndulo.

**Calibração (sistema do enunciado):** `C = [10 1 1; 1 10 1; 1 1 10]`, `v = (12, 12, 12)`, `a = 1`
→ `det(C) = 972`, `d = (1, 1, 1)`, amplitudes de 1 cm. Nenhum pêndulo rompe; o valor crítico é
`a_crit = 3 / max|d_i| = 3`.

---

## Compilar

Requisitos: `g++` com C++17, `make`, `pkg-config` e a biblioteca **SQLite3** com versão estática
(no Ubuntu/Debian: `sudo apt install build-essential pkg-config libsqlite3-dev`).

```
make          # gera ./pendulos.exe (executável estático)
make clean    # remove objetos e executável
```

O executável é ligado de forma estática (`-static`). O SQLite é usado apenas pelo benchmark
(`--init-db` e `--test-exemplos`). O aviso do linker sobre `dlopen` em programa estático vem do
SQLite e não afeta o funcionamento do programa.

## Executar

```
./pendulos.exe                         # menu interativo
./pendulos.exe exemplos/padrao.txt     # lê o arquivo e mostra o quadro-resposta dos dois métodos
./pendulos.exe --init-db               # cria database/trabalho.db com tabelas, métodos e sistemas
./pendulos.exe --test-exemplos 30      # benchmark: 30 repetições (1 a 100000)
```

Atalhos do `Makefile`:

```
make run                          # compila e abre o menu
make db                           # mesmo que --init-db
make test_exemplos                # benchmark com 30 repetições
make test_exemplos REPETICOES=100 # benchmark com outra quantidade de repetições
make zip                          # gera trabalho2_tema3.zip
```

Os comandos com banco de dados devem ser executados a partir da raiz do projeto, porque leem os
arquivos `database/*.sql`.

### Menu interativo

| Opção | O que faz |
|---|---|
| 1 | Carrega o sistema padrão do enunciado (calibração) |
| 2 | Lê um sistema pelo teclado |
| 3 | Lê um sistema de arquivo |
| 4 | Mostra o sistema carregado |
| 5 | Resolve com Cramer + Gauss |
| 6 | Resolve com Cramer + Gauss-Jordan |
| 7 | Resolve com os dois métodos e mostra o quadro-resposta lado a lado |
| 8 | Roda os 21 casos de teste, confere com a referência e grava `resultados.csv` |
| 9 | Gera os três gráficos SVG em `imagem/` a partir de `resultados.csv` |
| 0 | Sai |

As opções 5 e 6 mostram, para cada pêndulo, `d_i`, a amplitude `a·d_i` e a situação (`ok` ou
`ROMPE`), além de `det(C)`, maior amplitude, `a_crit`, resíduo `‖C·d − v‖∞` e número de operações.

A opção 9 precisa de um `resultados.csv` existente. Se ele não estiver na pasta, rode a opção 8 antes.

---

## Formato do arquivo de entrada

```
# comentários começam com '#'
n
a
C   (n*n números, linha a linha)
v   (n números)
```

Os números podem ser separados por espaço, tabulação ou quebra de linha. Vírgula decimal (`2,5`)
também é aceita.

**Validações** (feitas na leitura do teclado e do arquivo):

- `n` inteiro entre 1 e `N_MAX = 20`;
- `a > 0`;
- quantidade exata de números (`2 + n² + n` no arquivo);
- nenhum valor NaN ou infinito.

### Exemplos prontos (`exemplos/`)

| Arquivo | Conteúdo | Resultado esperado |
|---|---|---|
| `padrao.txt` | sistema do enunciado, `a = 1` | `d = (1, 1, 1)`, amplitudes de 1 cm, nenhum rompe |
| `teste.txt` | mesmo sistema de `padrao.txt` | igual ao padrão |
| `rompe.txt` | `C = I` (2×2), `v = (2, 1)`, `a = 2` | pêndulo 1 com amplitude de 4 cm: rompe |
| `singular.txt` | linha 3 = linha 1 + linha 2 | `det(C) = 0`: os dois métodos recusam |
| `invalido.txt` | falta um número em `C` | mensagem de erro de leitura |

---

## Como os métodos funcionam

### Determinante por Gauss (`detGauss`)

1. Trabalha em uma cópia `M` da matriz, para não alterar a original.
2. Define a tolerância relativa: `1e-12 × maior |a_ij|`.
3. Para cada coluna `k`:
   - faz o pivoteamento parcial, escolhendo o maior `|M(i,k)|` com `i ≥ k`;
   - se `|pivô| ≤ tolerância`, marca a matriz como singular e devolve 0;
   - se troca linhas, inverte o sinal do determinante;
   - multiplica o determinante pelo pivô e zera a coluna abaixo dele (só as colunas `j > k` são
     atualizadas).
4. Devolve `det = (−1)^t × produto dos pivôs`, em que `t` é o número de trocas de linha.

### Determinante por Gauss-Jordan (`detGaussJordan`)

Usa o mesmo pivoteamento, a mesma tolerância e o mesmo tratamento de matriz singular. A diferença
é que cada linha do pivô é dividida pelo pivô (o pivô vira 1) e a coluna é zerada **acima e
abaixo** dele, até a matriz virar a identidade. O determinante continua sendo
`(−1)^t × produto dos pivôs`.

### Regra de Cramer (`resolverCramer`)

1. Calcula `det(C)`. Se a matriz for singular, para e avisa.
2. Para cada pêndulo `i`, troca a coluna `i` de `C` por `v` (formando `C_i`) e calcula
   `d_i = det(C_i) / det(C)`.
3. Calcula a amplitude `a·d_i` e a maior amplitude em módulo.
4. Marca ruptura se alguma `|a·d_i| > 3 cm`. O critério é estrito: amplitude exatamente 3 cm não rompe.
5. Calcula o valor crítico `a_crit = 3 / max|d_i|` (infinito se todos os `d_i` forem 0) e o
   resíduo `‖C·d − v‖∞`.

`detGauss` e `detGaussJordan` têm a mesma assinatura (tipo `FuncaoDet`, em `Cramer.h`). Por isso
`resolverCramer` recebe o método de determinante como parâmetro, e o mesmo código roda com os dois.

### Contagem de operações

Conta multiplicações, divisões e subtrações em ponto flutuante. Comparações e trocas de linha não
entram.

- **Gauss:** 1 por pivô multiplicado no determinante, 1 por multiplicador `m` e 2 por atualização
  `M(i,j) − m·M(k,j)`. São 16 operações para n = 3 e 625 para n = 10 (cresce como `(2/3)·n³`).
- **Gauss-Jordan:** 1 por pivô no determinante, 1 por divisão da linha do pivô e 2 por atualização.
  São 18 operações para n = 3 (cresce como `n³`).
- **Cramer:** soma as `n + 1` chamadas do determinante e mais 2 operações por pêndulo (a divisão
  `det(C_i)/det(C)` e a multiplicação por `a`). Para n = 3: 70 operações com Gauss
  (`4 × 16 + 6`) e 78 com Gauss-Jordan (`4 × 18 + 6`).

O contador `operacoes` é **somado**, nunca zerado, dentro das funções de determinante, porque o
Cramer chama a mesma função `n + 1` vezes e precisa do total.

---

## Casos de teste e `resultados.csv` (opção 8 do menu)

`Models/teste.cpp` monta **21 casos de teste**:

- calibração do enunciado;
- variações de `a` (amplitude exatamente 3 cm e 4 cm);
- variações de `v` (incluindo deslocamento negativo);
- variações de `C` (pivô zero na posição (1,1), matriz 4×4 não simétrica, n = 1);
- os casos de `rompe.txt` e `singular.txt`;
- dois casos mal condicionados (linhas quase iguais e matriz de Hilbert 6×6);
- nove sistemas aleatórios com diagonal dominante (n = 2, 3, 4, 5, 6, 8, 10, 15 e 20), gerados com
  semente fixa.

Em 20 dos 21 casos (todos menos o singular), a solução `d` é escolhida antes e `v` é calculado como
`v = C·d`.

Cada caso é resolvido pelos dois métodos (42 execuções) e conferido contra uma **referência
independente**: eliminação de Gauss na matriz aumentada `[C | v]`, em `long double`, sem
determinantes e sem Cramer. O erro relativo de cada execução precisa ficar abaixo de
`max(1e-12, 100 · cond(C) · ε)`, com `ε ≈ 2,2·10⁻¹⁶`. Se a referência indica matriz singular,
o método também precisa recusar.

O resultado é gravado em `resultados.csv`, com uma linha por pêndulo, método e caso. As colunas são:

`caso, descricao, metodo, n, a, i, d_i, amplitude_i, rompe_i, d_ref_i, erro_ref_i, d_exata_i,
detC, max_amplitude, a_critico, rompe, residuo, operacoes, cond, erro_ref_max, validacao,
sucesso, singular, mensagem`

Esse arquivo é a fonte dos gráficos.

## Gráficos (opção 9 do menu)

Gerados em C++17 puro, sem bibliotecas de plotagem, na pasta `imagem/`:

- `operacoes_por_dimensao.svg`: operações de Cramer + Gauss e Cramer + Gauss-Jordan nos casos
  aleatórios, de n = 2 a n = 20;
- `custo_vs_erro.svg`: operações × erro máximo contra a referência, em escala logarítmica;
- `amplitude_maxima.svg`: maior amplitude de cada caso, com a linha do limite de 3 cm.

Os arquivos SVG abrem em qualquer navegador.

## Testes unitários (`tests/`)

São programas separados, com `main` próprio, e não entram no executável principal:

```
g++ -std=c++17 -Wall -Wextra -IModels -o test_gauss tests/tests_gauss.cpp Models/Gauss.cpp && ./test_gauss
g++ -std=c++17 -Wall -Wextra -IModels -o test_gj tests/tests_gauss_jordan.cpp Models/GaussJordan.cpp Models/Gauss.cpp && ./test_gj
```

- `tests_gauss.cpp`: 19 testes. Cobrem valores conhecidos, sinal nas trocas de linha, matrizes
  singulares, comparação com a expansão de Laplace em 120 matrizes aleatórias, contrato da
  interface e contagem de operações.
- `tests_gauss_jordan.cpp`: 27 testes, nas mesmas categorias, mais a comparação com o `detGauss`.

---

## Benchmark de tempo (SQLite)

O benchmark mede o tempo de quatro métodos: Cramer + Gauss, Cramer + Gauss-Jordan, Gauss direto e
Gauss-Jordan direto. Usa seis sistemas cadastrados em `database/exemplos_sistemas.sql`:

| ID | n | Descrição |
|---|---|---|
| 1001 | 3 | sistema do enunciado |
| 1002 | 2 | exige pivoteamento (`C[0][0] = 0`) |
| 1003 | 4 | denso, com diagonal dominante |
| 1004 | 10 | esparso tridiagonal |
| 1005 | 10 | tridiagonal, com dominância diagonal menor |
| 1006 | 8 | denso, com solução conhecida |

Cada execução é cronometrada em nanossegundos (`std::chrono::steady_clock`) e gravada na tabela
`execucoes` de `database/trabalho.db`, com deslocamentos, resíduo, erro relativo, tempo,
operações e situação. Cada chamada acrescenta novas observações. As medianas por sistema e método
são obtidas com:

```
sqlite3 database/trabalho.db < database/mediana_execucoes.sql
```

Os tempos dependem da máquina. O que se mantém entre execuções é a ordem: os métodos diretos são
mais rápidos que os baseados em Cramer, e Cramer + Gauss-Jordan é o mais lento.

---

## Estrutura do projeto

```
main.cpp                      ponto de entrada: menu, modo arquivo, --init-db e --test-exemplos
Makefile                      build estático e atalhos (run, db, test_exemplos, zip, clean)
Models/
  constantes.h                LIMITE_AMPLITUDE (3 cm) e N_MAX (20)
  Estruturas.h                Matriz, Vetor, Sistema e Resultado
  InterfaceMetodo.h           reúne os headers dos métodos
  Gauss.h / Gauss.cpp         detGauss
  GaussJordan.h / .cpp        detGaussJordan
  Cramer.h / Cramer.cpp       resolverCramer e o tipo FuncaoDet
  SolucaoDireta.h / .cpp      Gauss e Gauss-Jordan diretos (sem Cramer), usados no benchmark
  teste.h / teste.cpp         casos de teste, referência independente e resultados.csv
Views/
  Interface.h / .cpp          leitura, validação, impressão, quadro-resposta e menu
  Graficos.h / .cpp           gráficos SVG a partir de resultados.csv
  Quadros.h / .cpp            reservado (vazio): o quadro-resposta está em Interface.cpp
repositories/
  Database.h / .cpp           conexão com o SQLite e criação do banco
  TestadorExemplos.h / .cpp   execução e cronometragem do benchmark
database/                     scripts SQL: tabelas, métodos, sistemas e consulta de medianas
exemplos/                     arquivos de entrada prontos
tests/                        testes unitários de detGauss e detGaussJordan
imagem/                       gráficos SVG gerados pela opção 9
resultados.csv                saída da opção 8
```

### Divisão da equipe

| Papel | Responsabilidade |
|---|---|
| P1 | estrutura, entrada e saída, menu e build |
| P2 | `detGauss` e testes unitários |
| P3 | `detGaussJordan` e testes unitários |
| P4 | regra de Cramer, amplitudes, alerta de 3 cm, resíduo e `a_crit` |
| P5 | casos de teste, referência independente e `resultados.csv` |
| P6 | gráficos e análise dos resultados |

## Entrega (`make zip`)

`make zip` gera `trabalho2_tema3.zip` com:

- `main.cpp`, `Models/`, `Views/`, `repositories/`, os scripts de `database/`, `exemplos/`,
  `Makefile`, `README.md`;
- o executável `pendulos.exe`.

O enunciado exige que o arquivo entregue contenha também a **apresentação**, que precisa ser
adicionada ao `.zip` antes do envio.
