/**
 * @file GraphDominatingSets.h
 * @brief Abstract Data Type (ADT) & Algorithms for Computing Dominating Sets in
 * Graphs and Digraphs.
 *
 * Supports both UNDIRECTED graphs and DIRECTED graphs (Digraphs), featuring:
 *   - Out-Dominance (DOMINANCE_OUT): Every v not in D has an in-neighbor u in D
 * (u -> v).
 *   - In-Dominance (DOMINANCE_IN): Every v not in D has an out-neighbor w in D
 * (v -> w).
 *   - Backwards-compatible wrappers.
 *   - Minimum Dominating Set (Cardinality) & Minimum Weight Dominating Set.
 *
 * AED - DETI / UA
 * 2026/2027
 */

#ifndef GRAPH_DOMINATING_SETS_H
#define GRAPH_DOMINATING_SETS_H

#include <stdbool.h>

#include "Graph.h"
#include "IndicesSet.h"

/**
 * @brief Dominance mode for directed graphs.
 */
typedef enum {
  DOMINANCE_OUT = 0, /**< Out-Dominance (Forward): v in V\D needs an in-neighbor
                        u in D (u -> v). */
  DOMINANCE_IN = 1 /**< In-Dominance (Backward): v in V\D needs an out-neighbor
                      w in D (v -> w). */
} DominanceType;

/* ========================================================================= */
/* Dominating Set Verification                                              */
/* ========================================================================= */

/**
 * @brief Checks if vertSet is a valid dominating set of graph g under specified
 * dominance mode.
 *
 * @param g Pointer to the Graph.
 * @param vertSet Pointer to the candidate IndicesSet.
 * @param dom_type DOMINANCE_OUT or DOMINANCE_IN.
 * @return true if vertSet is a valid dominating set; false otherwise.
 */
bool GraphIsDominatingSetMode(const Graph* g, const IndicesSet* vertSet,
                              DominanceType dom_type);

/**
 * @brief Default wrapper checking for Out-Dominance (DOMINANCE_OUT).
 *
 * Compatible with standard course interface.
 */
bool GraphIsDominatingSet(const Graph* g, const IndicesSet* vertSet);

/* ========================================================================= */
/* Minimum Dominating Set (Cardinality)                                     */
/* ========================================================================= */

/**
 * @brief Computes a Minimum Dominating Set (minimum cardinality |D|) under
 * specified dominance mode.
 *
 * @param g Pointer to the Graph.
 * @param dom_type DOMINANCE_OUT or DOMINANCE_IN.
 * @return Pointer to a newly allocated IndicesSet containing the optimal set,
 * or NULL.
 */
IndicesSet* GraphComputeMinDominatingSetMode(const Graph* g,
                                             DominanceType dom_type);

/**
 * @brief Default wrapper computing Minimum Dominating Set under Out-Dominance.
 */
IndicesSet* GraphComputeMinDominatingSet(const Graph* g);

/* ========================================================================= */
/* Minimum Weight Dominating Set (Weighted Vertices)                         */
/* ========================================================================= */

/**
 * @brief Computes a Minimum Weight Dominating Set (minimum sum of vertex
 * weights) under specified dominance mode.
 *
 * @param g Pointer to the Graph.
 * @param dom_type DOMINANCE_OUT or DOMINANCE_IN.
 * @return Pointer to a newly allocated IndicesSet containing the optimal set,
 * or NULL.
 */
IndicesSet* GraphComputeMinWeightDominatingSetMode(const Graph* g,
                                                   DominanceType dom_type);

/**
 * @brief Default wrapper computing Minimum Weight Dominating Set under
 * Out-Dominance.
 */
IndicesSet* GraphComputeMinWeightDominatingSet(const Graph* g);

#endif  // GRAPH_DOMINATING_SETS_H
