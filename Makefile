# ==============================================================================
# AED 2026/2027 - 2º Projeto: Grafos Orientados e Conjuntos Dominantes
# DETI / Universidade de Aveiro
# ==============================================================================

# Compilador e Flags
CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2 -g -std=c17 -I.
LDFLAGS ?= -lm

# Valgrind e Flags de Verificação de Memória
VALGRIND ?= valgrind
VALGRIND_FLAGS ?= --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1

# Executáveis de Testes de Referência
TEST_EXECS = test_GraphGenerator test_Counters

# Executáveis de Testes e Benchmarks dos Estudantes
STUDENT_TEST_EXECS = test_IndicesSet_student test_Graph_student test_GraphDominatingSets_student
STUDENT_BENCHMARK_EXEC = benchmark_DominatingSets_student

.PHONY: all help tests run_tests benchmark benchmark-student student valgrind valgrind-tests valgrind-benchmark valgrind-benchmark-student valgrind-student clean

# Meta-alvo padrão: Compila os testes de referência
all: $(TEST_EXECS) $(STUDENT_TEST_EXECS) $(STUDENT_BENCHMARK_EXEC)

# Exibe ajuda sobre as metas do Makefile
help:
	@echo "========================================================================"
	@echo " AED 2026/2027 - Opções de Compilação (Makefile)"
	@echo "========================================================================"
	@echo "  make all                        - Compila todos os testes e o benchmark"
	@echo "  make tests                      - Compila e executa todos os testes unitários"
	@echo "  make benchmark                  - Compila e executa o benchmark dos estudantes"
	@echo "  make valgrind                   - Executa o Valgrind sobre os testes unitários"
	@echo "  make valgrind-benchmark         - Executa o Valgrind sobre o benchmark dos estudantes"
	@echo "  make clean                      - Remove executáveis, ficheiros objeto e temporários"
	@echo "========================================================================"

# --- Compilação dos Módulos Auxiliares (.o) ---

GraphGenerator.o: GraphGenerator.c GraphGenerator.h Graph.h IndicesSet.h
	$(CC) $(CFLAGS) -c $< -o $@

Counters.o: Counters.c Counters.h
	$(CC) $(CFLAGS) -c $< -o $@

# --- Compilação dos Módulos dos Estudantes (.o) ---

IndicesSet_student.o: IndicesSet_student.c IndicesSet.h
	$(CC) $(CFLAGS) -c $< -o $@

Graph_student.o: Graph_student.c Graph.h IndicesSet.h
	$(CC) $(CFLAGS) -c $< -o $@

GraphDominatingSets_student.o: GraphDominatingSets_student.c GraphDominatingSets.h Graph.h IndicesSet.h Counters.h
	$(CC) $(CFLAGS) -c $< -o $@

# --- Executáveis de Testes Unitários para os Módulos Auxiliares ---

test_GraphGenerator: test_GraphGenerator.c GraphGenerator.o Graph_student.o IndicesSet_student.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_Counters: test_Counters.c Counters.o GraphDominatingSets_student.o GraphGenerator.o Graph_student.o IndicesSet_student.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# --- Executável de Benchmarking ---

$(STUDENT_BENCHMARK_EXEC): benchmark_DominatingSets_student.c GraphDominatingSets_student.o GraphGenerator.o Counters.o Graph_student.o IndicesSet_student.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# --- Executáveis de Teste dos Estudantes ---

test_IndicesSet_student: test_IndicesSet.c IndicesSet_student.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_Graph_student: test_Graph.c Graph_student.o IndicesSet_student.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

test_GraphDominatingSets_student: test_GraphDominatingSets.c GraphDominatingSets_student.o Graph_student.o IndicesSet_student.o Counters.o GraphGenerator.o
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# --- Execução Automatizada dos Testes e Benchmarks ---

tests: run_tests

run_tests: $(TEST_EXECS) $(STUDENT_TEST_EXECS)
	@echo "------------------------------------------------------------------------"
	@echo " Executando Suíte de Testes Unitários de Referência"
	@echo "------------------------------------------------------------------------"
	@./test_IndicesSet_student
	@./test_Graph_student
	@./test_GraphGenerator
	@./test_Counters
	@./test_GraphDominatingSets_student

benchmark: $(STUDENT_BENCHMARK_EXEC)
	@echo "------------------------------------------------------------------------"
	@echo " Executando Suíte de Benchmarking dos Estudantes"
	@echo "------------------------------------------------------------------------"
	@./$(STUDENT_BENCHMARK_EXEC)

# --- Integração com o Valgrind ---

valgrind: $(TEST_EXECS) $(STUDENT_TEST_EXECS)
	@echo "------------------------------------------------------------------------"
	@echo " Executando Valgrind nos Testes dos Estudantes"
	@echo "------------------------------------------------------------------------"
	@for exec in $(STUDENT_TEST_EXECS); do \
		echo "\n=== [VALGRIND] Executável Estudante: $$exec ==="; \
		$(VALGRIND) $(VALGRIND_FLAGS) ./$$exec || exit 1; \
	done
	@echo "------------------------------------------------------------------------"
	@echo " Executando Valgrind nos Testes dos Modulos Auxiliares"
	@echo "------------------------------------------------------------------------"
	@for exec in $(TEST_EXECS); do \
		echo "\n=== [VALGRIND] Executável: $$exec ==="; \
		$(VALGRIND) $(VALGRIND_FLAGS) ./$$exec || exit 1; \
	done

valgrind-benchmark: $(STUDENT_BENCHMARK_EXEC)
	@echo "------------------------------------------------------------------------"
	@echo " Executando Valgrind no Benchmarking dos Estudantes"
	@echo "------------------------------------------------------------------------"
	$(VALGRIND) $(VALGRIND_FLAGS) ./$(STUDENT_BENCHMARK_EXEC)

# --- Limpeza de Ficheiros Gerados ---

clean:
	rm -f *.o $(TEST_EXECS) $(STUDENT_BENCHMARK_EXEC) $(STUDENT_TEST_EXECS)
	rm -f benchmark_results.csv temp_*.txt .graph_gen_tmp_*.txt
	@echo "Limpeza concluída."
