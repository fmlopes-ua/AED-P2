/**
 * @file Counters.c
 * @brief Global Execution Counters Implementation.
 *
 * AED - DETI / UA
 * 2026/2027
 */

#include <stdio.h>
#include <inttypes.h>
#include "Counters.h"

uint64_t g_subsets_generated = 0;
uint64_t g_dominance_checks = 0;
uint64_t g_vertex_checks = 0;
uint64_t g_neighbor_checks = 0;
uint64_t g_solutions_found = 0;
uint64_t g_best_updates = 0;

void CountersReset(void) {
    g_subsets_generated = 0;
    g_dominance_checks = 0;
    g_vertex_checks = 0;
    g_neighbor_checks = 0;
    g_solutions_found = 0;
    g_best_updates = 0;
}

void CountersPrint(void) {
    printf("--- Execution Counters Summary ---\n");
    printf("  Subsets Generated:  %" PRIu64 "\n", g_subsets_generated);
    printf("  Dominance Checks:   %" PRIu64 "\n", g_dominance_checks);
    printf("  Vertex Checks:      %" PRIu64 "\n", g_vertex_checks);
    printf("  Neighbor Checks:    %" PRIu64 "\n", g_neighbor_checks);
    printf("  Valid Solutions:    %" PRIu64 "\n", g_solutions_found);
    printf("  Optimal Updates:    %" PRIu64 "\n", g_best_updates);
    printf("----------------------------------\n");
}

void CountersPrintCSVHeader(FILE* f) {
    if (!f) return;
    fprintf(f, "SubsetsGenerated,DominanceChecks,VertexChecks,NeighborChecks,SolutionsFound,BestUpdates\n");
}

void CountersToCSV(FILE* f) {
    if (!f) return;
    fprintf(f, "%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 ",%" PRIu64 "\n",
            g_subsets_generated,
            g_dominance_checks,
            g_vertex_checks,
            g_neighbor_checks,
            g_solutions_found,
            g_best_updates);
}
