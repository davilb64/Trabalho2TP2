# Variáveis de compilação
CXX = g++
CXXFLAGS = -std=c++17 -Wall
COVERAGE_FLAGS = -ftest-coverage -fprofile-arcs
GTEST_FLAGS = -lgtest -lgtest_main -pthread

# Arquivos
SRC = monitora_logs.cpp
HEADER = monitora_logs.hpp
OBJ = monitora_logs.o
TEST_SRC = testa_monitora_logs.cpp
EXEC_TEST = testa_monitora_logs
MAIN_SRC = main.cpp
EXEC_MAIN = main

# compila tudo
all: $(EXEC_TEST) $(EXEC_MAIN)

# compila os testes
compile: $(EXEC_TEST)

# Executa os testes
test: $(EXEC_TEST)
	./$(EXEC_TEST)

# Executa o programa principal
run: $(EXEC_MAIN)
	./$(EXEC_MAIN)

# Regra para compilar o objeto da biblioteca
$(OBJ): $(SRC) $(HEADER)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -c $(SRC)

# Regra para linkar os testes
$(EXEC_TEST): $(TEST_SRC) $(OBJ) $(HEADER)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(OBJ) $(TEST_SRC) -o $(EXEC_TEST) $(GTEST_FLAGS)

# Regra para linkar o executável principal
$(EXEC_MAIN): $(MAIN_SRC) $(OBJ) $(HEADER)
	$(CXX) $(CXXFLAGS) $(OBJ) $(MAIN_SRC) -o $(EXEC_MAIN)

# cpplint !!
cpplint: $(SRC) $(HEADER) $(TEST_SRC) $(MAIN_SRC)
	cpplint $(SRC) $(HEADER) $(TEST_SRC) $(MAIN_SRC)

# cppcheck
cppcheck: $(SRC) $(HEADER) $(TEST_SRC) $(MAIN_SRC)
	cppcheck --enable=warning .

# valgrind
valgrind: $(EXEC_TEST)
	valgrind --leak-check=yes --log-file=valgrind.rpt ./$(EXEC_TEST)

# gcov
gcov: $(EXEC_TEST)
	./$(EXEC_TEST)
	@echo "\n--- COBERTURA DO CODIGO ---"
	@gcov $(SRC) | grep -A 2 "'monitora_logs.cpp'"
	@echo "-------------------------------"

# debug pelo gdb
debug:
	$(CXX) $(CXXFLAGS) -g -c $(SRC)
	$(CXX) $(CXXFLAGS) -g $(OBJ) $(TEST_SRC) -o $(EXEC_TEST) $(GTEST_FLAGS)
	gdb ./$(EXEC_TEST)

# limpa
clean:
	rm -rf *.o *.gcno *.gcda *.gcov *.rpt $(EXEC_TEST) $(EXEC_MAIN) html/ latex/ Logs/total_*