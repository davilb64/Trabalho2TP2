# Variáveis de compilação
CXX = g++
CXXFLAGS = -std=c++17 -Wall
COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage
GTEST_FLAGS = -lgtest -lgtest_main -pthread

# Arquivos
SRC = monitora_logs.cpp
HEADER = monitora_logs.hpp
OBJ = monitora_logs.o
TEST_SRC = testa_monitora_logs.cpp
EXEC = testa_monitora_logs

# compila tudo
all: $(EXEC)
	./$(EXEC)

# compila os testes
compile: $(EXEC)

# teste
test: $(EXEC)
	./$(EXEC)

$(OBJ): $(SRC) $(HEADER)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -c $(SRC)

$(EXEC): $(TEST_SRC) $(OBJ) $(HEADER)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(OBJ) $(TEST_SRC) -o $(EXEC) $(GTEST_FLAGS)

# cpplint !!
cpplint: $(SRC) $(HEADER) $(TEST_SRC)
	cpplint $(SRC) $(HEADER) $(TEST_SRC)

# cppcheck
cppcheck: $(SRC) $(HEADER) $(TEST_SRC)
	cppcheck --enable=warning .

# valgrind
valgrind: $(EXEC)
	valgrind --leak-check=yes --log-file=valgrind.rpt ./$(EXEC)

# gcov
gcov: $(EXEC)
	./$(EXEC)
	gcov $(SRC)

# debug pelo gdb
debug:
	$(CXX) $(CXXFLAGS) -g -c $(SRC)
	$(CXX) $(CXXFLAGS) -g $(OBJ) $(TEST_SRC) -o $(EXEC) $(GTEST_FLAGS)
	gdb ./$(EXEC)

# limpa
clean:
	rm -rf *.o *.gcno *.gcda *.gcov *.rpt $(EXEC) html/ latex/ Doxyfile
