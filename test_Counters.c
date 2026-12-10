/**
 * @file test_Counters.c
 * @brief Unit Test Suite for Counters Module and Instrumented GraphDominatingSets.
 *
 * AED - DETI / UA
 * 2026/2027
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "Graph.h"
#include "IndicesSet.h"
#include "GraphDominatingSets.h"
#include "Counters.h"
#include "GraphGenerator.h"

#define COLOR_RESET   "\033[0m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_RED     "\033[1;31m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_CYAN    "\033[1;36m"

static unsigned int g_tests_passed = 0;
static unsigned int g_tests_failed = 0;

#define RUN_TEST(test_func) do { \
    printf(COLOR_CYAN "Running %s..." COLOR_RESET " ", #test_func); \
    fflush(stdout); \
    test_func(); \
    printf(COLOR_GREEN "[PASSED]\n" COLOR_RESET); \
    g_tests_passed++; \
} while (0)

#define ASSERT_TRUE(cond) assert(cond)
#define ASSERT_FALSE(cond) assert(!(cond))
#define ASSERT_EQ_UINT64(a, b) assert((uint64_t)(a) == (uint64_t)(b))

static void test_counters_reset_and_basic(void) {
    CountersReset();
    ASSERT_EQ_UINT64(g_subsets_generated, 0);
    ASSERT_EQ_UINT64(g_dominance_checks, 0);
    ASSERT_EQ_UINT64(g_vertex_checks, 0);
    ASSERT_EQ_UINT64(g_neighbor_checks, 0);
    ASSERT_EQ_UINT64(g_solutions_found, 0);
    ASSERT_EQ_UINT64(g_best_updates, 0);
}

static void test_counters_on_star_graph(void) {
    /* 4-vertex star graph (2^4 = 16 candidate subsets) */
    Graph* star = GraphGenStar(4, false, false);
    ASSERT_TRUE(star != NULL);

    CountersReset();
    IndicesSet* mds = GraphComputeMinDominatingSet(star);
    ASSERT_TRUE(mds != NULL);

    /* Verify exact candidate subset count = 2^4 = 16 */
    ASSERT_EQ_UINT64(g_subsets_generated, 16);
    ASSERT_EQ_UINT64(g_dominance_checks, 16);
    ASSERT_TRUE(g_solutions_found > 0);
    ASSERT_TRUE(g_best_updates > 0);
    ASSERT_TRUE(g_vertex_checks > 0);

    IndicesSetDestroy(&mds);
    GraphDestroy(&star);
}

int main(void) {
    printf("=========================================================\n");
    printf(COLOR_YELLOW " AED 2026/2027 - Counters Module Unit Tests " COLOR_RESET "\n");
    printf("=========================================================\n\n");

    RUN_TEST(test_counters_reset_and_basic);
    RUN_TEST(test_counters_on_star_graph);

    printf("\n=========================================================\n");
    if (g_tests_failed == 0) {
        printf(COLOR_GREEN " ALL %u COUNTER TESTS PASSED SUCCESSFULLY!" COLOR_RESET "\n", g_tests_passed);
    } else {
        printf(COLOR_RED " %u TESTS FAILED OUT OF %u" COLOR_RESET "\n", g_tests_failed, g_tests_passed + g_tests_failed);
    }
    printf("=========================================================\n");

    return (g_tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
