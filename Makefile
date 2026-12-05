# Makefile - Tema 3 (Pendulos). Gera um executavel ESTATICO (sem DLLs/libs dinamicas).
#   make        -> compila ./pendulos
#   make run    -> compila e executa
#   make zip    -> gera trabalho2_tema3.zip (fontes + executavel + exemplos)
#   make clean  -> remove objetos e executavel

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -IModels -IViews
LDFLAGS  := -static
TARGET   := pendulos.exe

SRCS := main.cpp $(wildcard Models/*.cpp) $(wildcard Views/*.cpp)
OBJS := $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.cpp $(wildcard Models/*.h) $(wildcard Views/*.h)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

zip: $(TARGET)
	zip -r trabalho2_tema3.zip main.cpp Models Views exemplos Makefile README.md $(TARGET) \
	    -x "*.o"

clean:
	rm -f $(OBJS) $(TARGET) trabalho2_tema3.zip

.PHONY: all run zip clean
