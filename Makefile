# Makefile - Tema 3 (Pendulos). Gera um executavel ESTATICO (sem DLLs/libs dinamicas).
#   make        -> compila ./pendulos
#   make db     -> cria o banco e inicializa tabelas, metodos e sistemas de exemplo
#   make test_exemplos -> executa os sistemas cadastrados e salva cada resultado no SQLite
#   make run    -> compila e executa
#   make zip    -> gera trabalho2_tema3.zip (fontes + executavel + exemplos)
#   make clean  -> remove objetos e executavel

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -IModels -IViews
LDFLAGS  := -static
LDLIBS   := $(shell pkg-config --libs sqlite3)
TARGET   := pendulos.exe
REPETICOES ?= 30

SRCS := main.cpp $(wildcard Models/*.cpp) $(wildcard Views/*.cpp) $(wildcard repositories/*.cpp)
OBJS := $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

%.o: %.cpp $(wildcard Models/*.h) $(wildcard Views/*.h) $(wildcard repositories/*.h)
	$(CXX) $(CXXFLAGS) -c $< -o $@

db: $(TARGET)
	./$(TARGET) --init-db

test_exemplos: $(TARGET)
	./$(TARGET) --test-exemplos $(REPETICOES)

run: $(TARGET)
	./$(TARGET)

zip: $(TARGET)
	zip -r trabalho2_tema3.zip main.cpp Models Views repositories database/init.sql database/metodos.sql database/exemplos_sistemas.sql database/mediana_execucoes.sql exemplos Makefile README.md $(TARGET) \
	    -x "*.o"

clean:
	rm -f $(OBJS) $(TARGET) trabalho2_tema3.zip

.PHONY: all run db test_exemplos zip clean
