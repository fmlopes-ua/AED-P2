/**
 * @file GraphGenerator.h
 * @brief Graph Generator ADT for Synthetic Benchmarks and Test Datasets.
 *
 * Supports generating random graphs (Erdős–Rényi G(V,p) and G(V,E)),
 * special topologies (Star, Cycle, Path, Complete, Grid), configurable vertex/edge weights,
 * and direct export to disk in the standard text format supported by GraphFromFile.
 *
 * AED - DETI / UA
 * 2026/2027
 */

#ifndef GRAPH_GENERATOR_H
#define GRAPH_GENERATOR_H

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "Graph.h"

/**
 * @brief Parameters for random graph generation.
 */
typedef struct {
    uint16_t num_vertices;       /**< Number of vertices V [1, 65535] */
    double edge_probability;     /**< Edge probability p in [0.0, 1.0] for ER G(V,p) */
    uint32_t target_num_edges;   /**< Exact edge count E for G(V,E) model */
    bool is_digraph;             /**< true if directed, false if undirected */
    bool is_vertex_weighted;     /**< true to generate random double vertex weights */
    bool is_edge_weighted;       /**< true to generate random double edge weights */
    double min_vertex_weight;    /**< Minimum vertex weight (e.g. 1.0) */
    double max_vertex_weight;    /**< Maximum vertex weight (e.g. 100.0) */
    double min_edge_weight;      /**< Minimum edge weight (e.g. 1.0) */
    double max_edge_weight;      /**< Maximum edge weight (e.g. 10.0) */
    unsigned int seed;           /**< Pseudo-random generator seed (0 uses current time) */
} GraphGenParams;

/* ========================================================================= */
/* Default Parameters Builder                                                */
/* ========================================================================= */

/**
 * @brief Initializes a GraphGenParams struct with sensible default values.
 *
 * Default: V=10, p=0.2, Digraph=false, VertexWeighted=true, EdgeWeighted=false,
 * VertexWeight range=[1.0, 50.0], EdgeWeight range=[1.0, 10.0], Seed=42.
 */
GraphGenParams GraphGenDefaultParams(uint16_t num_vertices);

/* ========================================================================= */
/* Random Graph Generators                                                   */
/* ========================================================================= */

/**
 * @brief Generates an Erdős–Rényi random graph G(V, p).
 *
 * Each possible edge (u, v) is included independently with probability p.
 */
Graph* GraphGenRandomER(const GraphGenParams* params);

/**
 * @brief Generates a random graph G(V, E) with an exact number of edges.
 */
Graph* GraphGenRandomEdges(const GraphGenParams* params);

/* ========================================================================= */
/* Special Synthetic Topologies                                              */
/* ========================================================================= */

/**
 * @brief Generates a Star Graph K_{1, V-1} with center at vertex 0.
 *
 * Optimal Minimum Dominating Set size is always 1 (vertex 0).
 */
Graph* GraphGenStar(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted);

/**
 * @brief Generates a Cycle Graph C_V (0 -> 1 -> ... -> V-1 -> 0).
 *
 * Minimum Dominating Set size is ceil(V / 3).
 */
Graph* GraphGenCycle(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted);

/**
 * @brief Generates a Path Graph P_V (0 -> 1 -> ... -> V-1).
 */
Graph* GraphGenPath(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted);

/**
 * @brief Generates a Complete Graph K_V.
 */
Graph* GraphGenCompleteTopology(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted);

/**
 * @brief Generates a 2D Grid / Mesh Graph of size rows x cols.
 */
Graph* GraphGenGrid(uint16_t rows, uint16_t cols, bool is_digraph, bool is_vertex_weighted);

/* ========================================================================= */
/* File Export Helper                                                         */
/* ========================================================================= */

/**
 * @brief Writes a Graph structure out to a text file compatible with GraphFromFile.
 *
 * @param g Pointer to the Graph.
 * @param filename File path to write.
 * @return true if successful; false on NULL graph or file I/O error.
 */
bool GraphSaveToFile(const Graph* g, const char* filename);

/**
 * @brief Writes a Graph structure out to an open FILE stream compatible with GraphFromFile.
 *
 * @param g Pointer to the Graph.
 * @param f Open writable file pointer.
 * @return true if successful; false on error.
 */
bool GraphSaveToFileStream(const Graph* g, FILE* f);

#endif // GRAPH_GENERATOR_H
