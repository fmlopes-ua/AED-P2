/**
 * @file test_GraphDominatingSets.c
 * @brief Unit Test Suite for GraphDominatingSets Module (MDS / MWDS, Out-Dominance vs In-Dominance).
 *
 * AED - DETI / UA
 * 2026/2027
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include "Graph.h"
#include "IndicesSet.h"
#include "GraphDominatingSets.h"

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
#define ASSERT_EQ_INT(a, b) assert((a) == (b))
#define ASSERT_EQ_DOUBLE(a, b) assert(fabs((a) - (b)) < 1e-6)

/* Test 1: Undirected Star Graph Centered at 0 */
static void test_undirected_star_graph(void) {
    const char* tmp_fname = "temp_star_undir.txt";
    FILE* f = fopen(tmp_fname, "w");
    fprintf(f, "5 0 0 0\n0 1\n0 2\n0 3\n0 4\n");
    fclose(f);

    Graph* star = GraphFromFileName(tmp_fname);
    ASSERT_TRUE(star != NULL);

    /* Candidate {0} dominates all 5 vertices */
    IndicesSet* set0 = IndicesSetCreateEmpty(5);
    IndicesSetAdd(set0, 0);
    ASSERT_TRUE(GraphIsDominatingSet(star, set0));
    ASSERT_TRUE(GraphIsDominatingSetMode(star, set0, DOMINANCE_OUT));
    ASSERT_TRUE(GraphIsDominatingSetMode(star, set0, DOMINANCE_IN));
    IndicesSetDestroy(&set0);

    /* Candidate {1, 2, 3, 4} also dominates (covers 0 and themselves) */
    IndicesSet* set_leaves = IndicesSetCreateEmpty(5);
    IndicesSetAdd(set_leaves, 1);
    IndicesSetAdd(set_leaves, 2);
    IndicesSetAdd(set_leaves, 3);
    IndicesSetAdd(set_leaves, 4);
    ASSERT_TRUE(GraphIsDominatingSet(star, set_leaves));
    IndicesSetDestroy(&set_leaves);

    /* Candidate {1, 2} does NOT dominate 3 or 4 */
    IndicesSet* set_partial = IndicesSetCreateEmpty(5);
    IndicesSetAdd(set_partial, 1);
    IndicesSetAdd(set_partial, 2);
    ASSERT_FALSE(GraphIsDominatingSet(star, set_partial));
    IndicesSetDestroy(&set_partial);

    /* Compute Min Dominating Set (Cardinality) -> Optimal size = 1 ({0}) */
    IndicesSet* mds = GraphComputeMinDominatingSet(star);
    ASSERT_TRUE(mds != NULL);
    ASSERT_EQ_INT(IndicesSetGetNumElems(mds), 1);
    ASSERT_TRUE(IndicesSetContains(mds, 0));
    IndicesSetDestroy(&mds);

    GraphDestroy(&star);
    remove(tmp_fname);
}

/* Test 2: Directed Cycle Graph 0 -> 1 -> 2 -> 3 -> 0 */
static void test_directed_cycle_graph(void) {
    const char* tmp_fname = "temp_dir_cycle.txt";
    FILE* f = fopen(tmp_fname, "w");
    fprintf(f, "4 1 0 0\n0 1\n1 2\n2 3\n3 0\n");
    fclose(f);

    Graph* cycle = GraphFromFileName(tmp_fname);
    ASSERT_TRUE(cycle != NULL);

    /* In a 4-cycle, 2 vertices are needed for DOMINANCE_OUT: e.g. {0, 2} */
    IndicesSet* set_0_2 = IndicesSetCreateEmpty(4);
    IndicesSetAdd(set_0_2, 0);
    IndicesSetAdd(set_0_2, 2);
    ASSERT_TRUE(GraphIsDominatingSetMode(cycle, set_0_2, DOMINANCE_OUT));
    ASSERT_TRUE(GraphIsDominatingSetMode(cycle, set_0_2, DOMINANCE_IN));
    IndicesSetDestroy(&set_0_2);

    /* {0} alone does not dominate 2 or 3 in DOMINANCE_OUT */
    IndicesSet* set0 = IndicesSetCreateEmpty(4);
    IndicesSetAdd(set0, 0);
    ASSERT_FALSE(GraphIsDominatingSetMode(cycle, set0, DOMINANCE_OUT));
    IndicesSetDestroy(&set0);

    /* Min Dominating Set for 4-cycle -> size 2 */
    IndicesSet* mds_out = GraphComputeMinDominatingSetMode(cycle, DOMINANCE_OUT);
    ASSERT_TRUE(mds_out != NULL);
    ASSERT_EQ_INT(IndicesSetGetNumElems(mds_out), 2);
    IndicesSetDestroy(&mds_out);

    GraphDestroy(&cycle);
    remove(tmp_fname);
}

/* Test 3: Out-Dominance vs In-Dominance Distinction on Asymmetric Digraph */
static void test_out_vs_in_dominance(void) {
    /* Star pointing outwards: 0 -> 1, 0 -> 2, 0 -> 3 */
    const char* tmp_fname = "temp_out_star.txt";
    FILE* f = fopen(tmp_fname, "w");
    fprintf(f, "4 1 0 0\n0 1\n0 2\n0 3\n");
    fclose(f);

    Graph* g = GraphFromFileName(tmp_fname);
    ASSERT_TRUE(g != NULL);

    IndicesSet* set0 = IndicesSetCreateEmpty(4);
    IndicesSetAdd(set0, 0);

    /* Under DOMINANCE_OUT: {0} dominates 1, 2, 3 because 0 -> 1, 0 -> 2, 0 -> 3. VALID! */
    ASSERT_TRUE(GraphIsDominatingSetMode(g, set0, DOMINANCE_OUT));

    /* Under DOMINANCE_IN: {0} requires 1, 2, 3 to have outgoing arcs to 0. But 1, 2, 3 have NO arcs to 0! INVALID! */
    ASSERT_FALSE(GraphIsDominatingSetMode(g, set0, DOMINANCE_IN));

    IndicesSetDestroy(&set0);

    /* Under DOMINANCE_IN, valid set must be {1, 2, 3} (leaves point nowhere, 0 points to 1,2,3) */
    IndicesSet* set_leaves = IndicesSetCreateEmpty(4);
    IndicesSetAdd(set_leaves, 1);
    IndicesSetAdd(set_leaves, 2);
    IndicesSetAdd(set_leaves, 3);
    ASSERT_TRUE(GraphIsDominatingSetMode(g, set_leaves, DOMINANCE_IN));
    IndicesSetDestroy(&set_leaves);

    GraphDestroy(&g);
    remove(tmp_fname);
}

/* Test 4: Weighted Minimum Dominating Set (MWDS) */
static void test_minimum_weight_dominating_set(void) {
    const char* tmp_fname = "temp_mwds.txt";
    FILE* f = fopen(tmp_fname, "w");
    fprintf(f, "3 0 1 0\nV 0 100.0\nV 1 2.0\nV 2 3.0\n0 1\n0 2\n");
    fclose(f);

    Graph* g = GraphFromFileName(tmp_fname);
    ASSERT_TRUE(g != NULL);

    /* Cardinality MDS chooses {0} (size 1, weight 100.0) */
    IndicesSet* mds = GraphComputeMinDominatingSet(g);
    ASSERT_EQ_INT(IndicesSetGetNumElems(mds), 1);
    ASSERT_TRUE(IndicesSetContains(mds, 0));
    IndicesSetDestroy(&mds);

    /* Minimum Weight MDS (MWDS) chooses {1, 2} (size 2, total weight 2.0 + 3.0 = 5.0 < 100.0) */
    IndicesSet* mwds = GraphComputeMinWeightDominatingSet(g);
    ASSERT_TRUE(mwds != NULL);
    ASSERT_EQ_INT(IndicesSetGetNumElems(mwds), 2);
    ASSERT_TRUE(IndicesSetContains(mwds, 1));
    ASSERT_TRUE(IndicesSetContains(mwds, 2));
    ASSERT_FALSE(IndicesSetContains(mwds, 0));
    ASSERT_EQ_DOUBLE(GraphComputeSetVertexWeight(g, mwds), 5.0);
    IndicesSetDestroy(&mwds);

    GraphDestroy(&g);
    remove(tmp_fname);
}

int main(void) {
    printf("=========================================================\n");
    printf(COLOR_YELLOW " AED 2026/2027 - GraphDominatingSets Unit Tests " COLOR_RESET "\n");
    printf("=========================================================\n\n");

    RUN_TEST(test_undirected_star_graph);
    RUN_TEST(test_directed_cycle_graph);
    RUN_TEST(test_out_vs_in_dominance);
    RUN_TEST(test_minimum_weight_dominating_set);

    printf("\n=========================================================\n");
    if (g_tests_failed == 0) {
        printf(COLOR_GREEN " ALL %u DOMINATING SET TESTS PASSED SUCCESSFULLY!" COLOR_RESET "\n", g_tests_passed);
    } else {
        printf(COLOR_RED " %u TESTS FAILED OUT OF %u" COLOR_RESET "\n", g_tests_failed, g_tests_passed + g_tests_failed);
    }
    printf("=========================================================\n");

    return (g_tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
