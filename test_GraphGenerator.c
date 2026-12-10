/**
 * @file test_GraphGenerator.c
 * @brief Comprehensive Unit Test Suite for GraphGenerator Module.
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
#define ASSERT_EQ_INT(a, b) assert((a) == (b))
#define ASSERT_EQ_DOUBLE(a, b) assert(fabs((a) - (b)) < 1e-6)

static void test_random_er_generation(void) {
    GraphGenParams p = GraphGenDefaultParams(15);
    p.edge_probability = 0.3;
    p.is_digraph = false;
    p.is_vertex_weighted = true;

    Graph* g = GraphGenRandomER(&p);
    ASSERT_TRUE(g != NULL);
    ASSERT_EQ_INT(GraphGetNumVertices(g), 15);
    ASSERT_FALSE(GraphIsDigraph(g));
    ASSERT_TRUE(GraphIsVertexWeighted(g));
    ASSERT_TRUE(GraphCheckInvariants(g));

    GraphDestroy(&g);
}

static void test_star_generation(void) {
    Graph* star = GraphGenStar(10, false, true);
    ASSERT_TRUE(star != NULL);
    ASSERT_EQ_INT(GraphGetNumVertices(star), 10);
    ASSERT_EQ_INT(GraphGetNumEdges(star), 9);
    ASSERT_EQ_INT(GraphGetVertexDegree(star, 0), 9);
    ASSERT_TRUE(GraphCheckInvariants(star));

    GraphDestroy(&star);
}

static void test_cycle_generation(void) {
    Graph* cycle = GraphGenCycle(8, true, true);
    ASSERT_TRUE(cycle != NULL);
    ASSERT_EQ_INT(GraphGetNumVertices(cycle), 8);
    ASSERT_EQ_INT(GraphGetNumEdges(cycle), 8);
    for (uint16_t v = 0; v < 8; v++) {
        ASSERT_EQ_INT(GraphGetVertexOutDegree(cycle, v), 1);
        ASSERT_EQ_INT(GraphGetVertexInDegree(cycle, v), 1);
    }
    ASSERT_TRUE(GraphCheckInvariants(cycle));

    GraphDestroy(&cycle);
}

static void test_grid_generation(void) {
    Graph* grid = GraphGenGrid(3, 4, false, true);
    ASSERT_TRUE(grid != NULL);
    ASSERT_EQ_INT(GraphGetNumVertices(grid), 12);
    ASSERT_EQ_INT(GraphGetNumEdges(grid), 17);
    ASSERT_TRUE(GraphCheckInvariants(grid));

    GraphDestroy(&grid);
}

static void test_file_export_roundtrip(void) {
    GraphGenParams p = GraphGenDefaultParams(12);
    p.edge_probability = 0.25;
    p.is_digraph = true;
    p.is_vertex_weighted = true;

    Graph* g_orig = GraphGenRandomER(&p);
    ASSERT_TRUE(g_orig != NULL);

    const char* export_fname = "temp_export_test.txt";
    ASSERT_TRUE(GraphSaveToFile(g_orig, export_fname));

    Graph* g_reloaded = GraphFromFileName(export_fname);
    ASSERT_TRUE(g_reloaded != NULL);

    ASSERT_EQ_INT(GraphGetNumVertices(g_reloaded), GraphGetNumVertices(g_orig));
    ASSERT_EQ_INT(GraphGetNumEdges(g_reloaded), GraphGetNumEdges(g_orig));
    ASSERT_EQ_INT(GraphIsDigraph(g_reloaded), GraphIsDigraph(g_orig));
    ASSERT_EQ_INT(GraphIsVertexWeighted(g_reloaded), GraphIsVertexWeighted(g_orig));

    for (uint16_t v = 0; v < 12; v++) {
        ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g_reloaded, v), GraphGetVertexWeight(g_orig, v));
        ASSERT_EQ_INT(GraphGetVertexOutDegree(g_reloaded, v), GraphGetVertexOutDegree(g_orig, v));
    }

    ASSERT_TRUE(GraphCheckInvariants(g_reloaded));

    GraphDestroy(&g_orig);
    GraphDestroy(&g_reloaded);
    remove(export_fname);
}

int main(void) {
    printf("=========================================================\n");
    printf(COLOR_YELLOW " AED 2026/2027 - GraphGenerator Unit Test Suite " COLOR_RESET "\n");
    printf("=========================================================\n\n");

    RUN_TEST(test_random_er_generation);
    RUN_TEST(test_star_generation);
    RUN_TEST(test_cycle_generation);
    RUN_TEST(test_grid_generation);
    RUN_TEST(test_file_export_roundtrip);

    printf("\n=========================================================\n");
    if (g_tests_failed == 0) {
        printf(COLOR_GREEN " ALL %u GRAPH GENERATOR TESTS PASSED SUCCESSFULLY!" COLOR_RESET "\n", g_tests_passed);
    } else {
        printf(COLOR_RED " %u TESTS FAILED OUT OF %u" COLOR_RESET "\n", g_tests_failed, g_tests_passed + g_tests_failed);
    }
    printf("=========================================================\n");

    return (g_tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
