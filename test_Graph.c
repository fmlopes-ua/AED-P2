/**
 * @file test_Graph.c
 * @brief Comprehensive Unit Test Suite for the Graph ADT (CSR + CSC + IndicesSet Integration).
 *
 * This test suite validates all modules and edge cases of the Graph ADT:
 *   - Creation & Destruction (Empty, Complete, NULL pointers)
 *   - Graph Properties & Flags (V, E, Digraph, Weighted Vertices/Edges)
 *   - Vertex Weights (Get/Set, Defaults, Boundary checks)
 *   - File I/O Parsing & Serialization (Header parsing, Vertex weights, Edge weights, Comments)
 *   - Edge Queries & Binary Search Lookup (CSR Outgoing, CSC Incoming)
 *   - Degree Queries under Logical Vertex Deactivation (OutDegree, InDegree, TotalDegree)
 *   - Logical Activity & Masking via IndicesSet (Single activation, Bulk masking, Resets)
 *   - Zero-Allocation Neighbor Queries (Out-Neighbors, In-Neighbors)
 *   - Combinatorial Set Weight Accumulation (GraphComputeSetVertexWeight)
 *   - Invariant Audits & Visual Exports (GraphCheckInvariants, DOT export)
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

/* Terminal Colors for Unit Test Output */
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

/* ========================================================================= */
/* Test Module 1: Creation and Destruction                                  */
/* ========================================================================= */

static void test_creation_destruction(void) {
    /* Test NULL parameter handling */
    ASSERT_TRUE(GraphCreateEmpty(0, true, false, false) == NULL);
    
    Graph* g_null = NULL;
    GraphDestroy(&g_null); /* Should not crash */
    ASSERT_TRUE(g_null == NULL);

    /* Test Empty Directed Unweighted Graph */
    Graph* g1 = GraphCreateEmpty(10, true, false, false);
    ASSERT_TRUE(g1 != NULL);
    ASSERT_EQ_INT(GraphGetNumVertices(g1), 10);
    ASSERT_EQ_INT(GraphGetNumEdges(g1), 0);
    ASSERT_TRUE(GraphIsDigraph(g1));
    ASSERT_FALSE(GraphIsVertexWeighted(g1));
    ASSERT_FALSE(GraphIsEdgeWeighted(g1));
    ASSERT_TRUE(GraphCheckInvariants(g1));
    GraphDestroy(&g1);
    ASSERT_TRUE(g1 == NULL);

    /* Test Complete Directed Graph (K_5) */
    Graph* g_k5_dig = GraphCreateComplete(5, true);
    ASSERT_TRUE(g_k5_dig != NULL);
    ASSERT_EQ_INT(GraphGetNumVertices(g_k5_dig), 5);
    ASSERT_EQ_INT(GraphGetNumEdges(g_k5_dig), 20); /* 5 * 4 arcs */
    ASSERT_TRUE(GraphIsDigraph(g_k5_dig));
    ASSERT_TRUE(GraphCheckInvariants(g_k5_dig));
    GraphDestroy(&g_k5_dig);

    /* Test Complete Undirected Graph (K_4) */
    Graph* g_k4_undig = GraphCreateComplete(4, false);
    ASSERT_TRUE(g_k4_undig != NULL);
    ASSERT_EQ_INT(GraphGetNumVertices(g_k4_undig), 4);
    ASSERT_EQ_INT(GraphGetNumEdges(g_k4_undig), 6); /* 4 * 3 / 2 edges */
    ASSERT_FALSE(GraphIsDigraph(g_k4_undig));
    ASSERT_TRUE(GraphCheckInvariants(g_k4_undig));
    GraphDestroy(&g_k4_undig);
}

/* ========================================================================= */
/* Test Module 2: Vertex Weights                                             */
/* ========================================================================= */

static void test_vertex_weights(void) {
    /* Test Default Unweighted Vertex behavior (returns 1.0) */
    Graph* g_unweighted = GraphCreateEmpty(5, true, false, false);
    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g_unweighted, 0), 1.0);
    ASSERT_FALSE(GraphSetVertexWeight(g_unweighted, 0, 5.5)); /* Should fail if not vertex-weighted */
    GraphDestroy(&g_unweighted);

    /* Test Vertex-Weighted Graph */
    Graph* g = GraphCreateEmpty(4, true, true, false);
    ASSERT_TRUE(GraphIsVertexWeighted(g));

    /* Check initial default weights (1.0) */
    for (uint16_t v = 0; v < 4; v++) {
        ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, v), 1.0);
    }

    /* Set custom vertex weights */
    ASSERT_TRUE(GraphSetVertexWeight(g, 0, 10.5));
    ASSERT_TRUE(GraphSetVertexWeight(g, 1, 20.0));
    ASSERT_TRUE(GraphSetVertexWeight(g, 2, 0.25));
    ASSERT_TRUE(GraphSetVertexWeight(g, 3, 100.0));

    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, 0), 10.5);
    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, 1), 20.0);
    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, 2), 0.25);
    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, 3), 100.0);

    /* Out of bounds checks */
    ASSERT_FALSE(GraphSetVertexWeight(g, 4, 50.0));
    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, 4), 0.0);

    ASSERT_TRUE(GraphCheckInvariants(g));
    GraphDestroy(&g);
}

/* ========================================================================= */
/* Test Module 3: File I/O Parsing                                          */
/* ========================================================================= */

static void test_file_io(void) {
    const char* tmp_filename = "test_graph_temp.txt";
    FILE* f = fopen(tmp_filename, "w");
    ASSERT_TRUE(f != NULL);

    /* Write a sample graph text file */
    fprintf(f, "# Sample Graph File for Unit Testing\n");
    fprintf(f, "5 1 1 1\n"); /* 5 vertices, Digraph=1, VertexWeighted=1, EdgeWeighted=1 */
    fprintf(f, "V 0 12.5\n");
    fprintf(f, "V 2 8.0\n");
    fprintf(f, "0 1 2.5\n");
    fprintf(f, "0 2 1.0\n");
    fprintf(f, "1 3 4.0\n");
    fprintf(f, "2 3 0.5\n");
    fprintf(f, "3 4 3.0\n");
    fclose(f);

    /* Load graph from file */
    Graph* g = GraphFromFileName(tmp_filename);
    ASSERT_TRUE(g != NULL);

    ASSERT_EQ_INT(GraphGetNumVertices(g), 5);
    ASSERT_EQ_INT(GraphGetNumEdges(g), 5);
    ASSERT_TRUE(GraphIsDigraph(g));
    ASSERT_TRUE(GraphIsVertexWeighted(g));
    ASSERT_TRUE(GraphIsEdgeWeighted(g));

    /* Check vertex weights */
    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, 0), 12.5);
    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, 1), 1.0); /* Default */
    ASSERT_EQ_DOUBLE(GraphGetVertexWeight(g, 2), 8.0);

    /* Check edges and edge weights */
    ASSERT_TRUE(GraphHasEdge(g, 0, 1));
    ASSERT_EQ_DOUBLE(GraphGetEdgeWeight(g, 0, 1), 2.5);

    ASSERT_TRUE(GraphHasEdge(g, 0, 2));
    ASSERT_EQ_DOUBLE(GraphGetEdgeWeight(g, 0, 2), 1.0);

    ASSERT_TRUE(GraphHasEdge(g, 2, 3));
    ASSERT_EQ_DOUBLE(GraphGetEdgeWeight(g, 2, 3), 0.5);

    ASSERT_FALSE(GraphHasEdge(g, 1, 0)); /* Directed! */

    ASSERT_TRUE(GraphCheckInvariants(g));
    GraphDestroy(&g);

    remove(tmp_filename);
}

/* ========================================================================= */
/* Test Module 4: Edge Queries and CSR/CSC Symmetry                         */
/* ========================================================================= */

static void test_edge_queries_csr_csc(void) {
    /* Create Complete Digraph K_4 */
    Graph* g = GraphCreateComplete(4, true);

    for (uint16_t u = 0; u < 4; u++) {
        for (uint16_t v = 0; v < 4; v++) {
            if (u != v) {
                ASSERT_TRUE(GraphHasEdge(g, u, v));
                ASSERT_EQ_DOUBLE(GraphGetEdgeWeight(g, u, v), 1.0);
            } else {
                ASSERT_FALSE(GraphHasEdge(g, u, v)); /* No self loops in K_4 */
            }
        }
    }

    /* Out degree and In degree for complete graph K_4 */
    for (uint16_t v = 0; v < 4; v++) {
        ASSERT_EQ_INT(GraphGetVertexOutDegree(g, v), 3);
        ASSERT_EQ_INT(GraphGetVertexInDegree(g, v), 3);
        ASSERT_EQ_INT(GraphGetVertexDegree(g, v), 3);
    }

    ASSERT_TRUE(GraphCheckInvariants(g));
    GraphDestroy(&g);
}

/* ========================================================================= */
/* Test Module 5: Logical Vertex Deactivation & Subgraph Masking             */
/* ========================================================================= */

static void test_vertex_activity_masking(void) {
    Graph* g = GraphCreateComplete(5, true);

    /* All 5 vertices initially active */
    const IndicesSet* active = GraphGetActiveVertices(g);
    ASSERT_EQ_INT(IndicesSetGetNumElems(active), 5);
    for (uint16_t v = 0; v < 5; v++) {
        ASSERT_TRUE(GraphIsVertexActive(g, v));
    }

    /* Deactivate vertex 2 */
    ASSERT_TRUE(GraphSetVertexActive(g, 2, false));
    ASSERT_FALSE(GraphIsVertexActive(g, 2));
    ASSERT_EQ_INT(IndicesSetGetNumElems(GraphGetActiveVertices(g)), 4);

    /* Check edge connectivity after deactivating vertex 2 */
    ASSERT_FALSE(GraphHasEdge(g, 0, 2)); /* Target inactive */
    ASSERT_FALSE(GraphHasEdge(g, 2, 1)); /* Source inactive */
    ASSERT_TRUE(GraphHasEdge(g, 0, 1));  /* Both active */

    /* Out degree and In degree of active vertex 0 should drop from 4 to 3 */
    ASSERT_EQ_INT(GraphGetVertexOutDegree(g, 0), 3);
    ASSERT_EQ_INT(GraphGetVertexInDegree(g, 0), 3);

    /* Out degree and In degree of deactivated vertex 2 should be 0 */
    ASSERT_EQ_INT(GraphGetVertexOutDegree(g, 2), 0);
    ASSERT_EQ_INT(GraphGetVertexInDegree(g, 2), 0);

    /* Bulk Subgraph Masking via IndicesSet */
    IndicesSet* mask = IndicesSetCreateEmpty(5);
    IndicesSetAdd(mask, 0);
    IndicesSetAdd(mask, 3);
    ASSERT_TRUE(GraphSetActiveVertices(g, mask));
    IndicesSetDestroy(&mask);

    ASSERT_TRUE(GraphIsVertexActive(g, 0));
    ASSERT_FALSE(GraphIsVertexActive(g, 1));
    ASSERT_FALSE(GraphIsVertexActive(g, 2));
    ASSERT_TRUE(GraphIsVertexActive(g, 3));
    ASSERT_FALSE(GraphIsVertexActive(g, 4));

    ASSERT_EQ_INT(GraphGetVertexOutDegree(g, 0), 1); /* Only edge (0 -> 3) remains active */

    /* Reset activity back to full graph */
    GraphResetActiveVertices(g);
    for (uint16_t v = 0; v < 5; v++) {
        ASSERT_TRUE(GraphIsVertexActive(g, v));
    }
    ASSERT_EQ_INT(GraphGetVertexOutDegree(g, 0), 4);

    ASSERT_TRUE(GraphCheckInvariants(g));
    GraphDestroy(&g);
}

/* ========================================================================= */
/* Test Module 6: Zero-Allocation Neighbor Queries                          */
/* ========================================================================= */

static void test_zero_allocation_neighbors(void) {
    /* Create a Star Graph centered at 0: 0 -> 1, 0 -> 2, 0 -> 3, 0 -> 4 */
    const char* tmp_filename = "test_star_graph.txt";
    FILE* f = fopen(tmp_filename, "w");
    fprintf(f, "5 1 0 0\n");
    fprintf(f, "0 1\n0 2\n0 3\n0 4\n");
    fclose(f);

    Graph* g = GraphFromFileName(tmp_filename);
    ASSERT_TRUE(g != NULL);

    uint16_t buffer[5];

    /* Fetch outgoing active neighbors of vertex 0 */
    uint32_t out_count = GraphGetActiveOutNeighbors(g, 0, buffer);
    ASSERT_EQ_INT(out_count, 4);
    ASSERT_EQ_INT(buffer[0], 1);
    ASSERT_EQ_INT(buffer[1], 2);
    ASSERT_EQ_INT(buffer[2], 3);
    ASSERT_EQ_INT(buffer[3], 4);

    /* Fetch incoming active neighbors of vertex 3 (CSC) */
    uint32_t in_count = GraphGetActiveInNeighbors(g, 3, buffer);
    ASSERT_EQ_INT(in_count, 1);
    ASSERT_EQ_INT(buffer[0], 0);

    /* Deactivate vertex 2 and re-query */
    GraphSetVertexActive(g, 2, false);
    out_count = GraphGetActiveOutNeighbors(g, 0, buffer);
    ASSERT_EQ_INT(out_count, 3);
    ASSERT_EQ_INT(buffer[0], 1);
    ASSERT_EQ_INT(buffer[1], 3);
    ASSERT_EQ_INT(buffer[2], 4);

    ASSERT_TRUE(GraphCheckInvariants(g));
    GraphDestroy(&g);
    remove(tmp_filename);
}

/* ========================================================================= */
/* Test Module 7: Combinatorial Set Weight Accumulation                     */
/* ========================================================================= */

static void test_set_weight_computation(void) {
    Graph* g = GraphCreateEmpty(5, true, true, false);
    GraphSetVertexWeight(g, 0, 10.0);
    GraphSetVertexWeight(g, 1, 20.0);
    GraphSetVertexWeight(g, 2, 30.0);
    GraphSetVertexWeight(g, 3, 40.0);
    GraphSetVertexWeight(g, 4, 50.0);

    IndicesSet* set = IndicesSetCreateEmpty(5);
    IndicesSetAdd(set, 1);
    IndicesSetAdd(set, 3);
    IndicesSetAdd(set, 4);

    /* Sum of active vertices {1, 3, 4} -> 20 + 40 + 50 = 110.0 */
    double sum = GraphComputeSetVertexWeight(g, set);
    ASSERT_EQ_DOUBLE(sum, 110.0);

    /* Deactivate vertex 3 -> sum becomes 20 + 50 = 70.0 */
    GraphSetVertexActive(g, 3, false);
    sum = GraphComputeSetVertexWeight(g, set);
    ASSERT_EQ_DOUBLE(sum, 70.0);

    IndicesSetDestroy(&set);
    ASSERT_TRUE(GraphCheckInvariants(g));
    GraphDestroy(&g);
}

/* ========================================================================= */
/* Test Module 8: DOT File Export and Display                                */
/* ========================================================================= */

static void test_dot_export(void) {
    Graph* g = GraphCreateComplete(3, true);

    const char* dot_filename = "test_graph_export.dot";
    FILE* f = fopen(dot_filename, "w");
    ASSERT_TRUE(f != NULL);

    GraphToDOTFile(g, f);
    fclose(f);

    /* Verify file exists and is non-empty */
    FILE* f_check = fopen(dot_filename, "r");
    ASSERT_TRUE(f_check != NULL);
    fseek(f_check, 0, SEEK_END);
    long size = ftell(f_check);
    fclose(f_check);

    ASSERT_TRUE(size > 0);

    remove(dot_filename);
    GraphDestroy(&g);
}

/* ========================================================================= */
/* Main Test Runner                                                          */
/* ========================================================================= */

int main(void) {
    printf("=========================================================\n");
    printf(COLOR_YELLOW " AED 2026/2027 - Graph ADT Unit Test Suite (CSR+CSC) " COLOR_RESET "\n");
    printf("=========================================================\n\n");

    RUN_TEST(test_creation_destruction);
    RUN_TEST(test_vertex_weights);
    RUN_TEST(test_file_io);
    RUN_TEST(test_edge_queries_csr_csc);
    RUN_TEST(test_vertex_activity_masking);
    RUN_TEST(test_zero_allocation_neighbors);
    RUN_TEST(test_set_weight_computation);
    RUN_TEST(test_dot_export);

    printf("\n=========================================================\n");
    if (g_tests_failed == 0) {
        printf(COLOR_GREEN " ALL %u GRAPH TEST MODULES PASSED SUCCESSFULLY!" COLOR_RESET "\n", g_tests_passed);
    } else {
        printf(COLOR_RED " %u TESTS FAILED OUT OF %u" COLOR_RESET "\n", g_tests_failed, g_tests_passed + g_tests_failed);
    }
    printf("=========================================================\n");

    return (g_tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
