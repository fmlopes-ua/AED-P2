/**
 * @file Graph.h
 * @brief Abstract Data Type (ADT) for a Directed/Undirected, Weighted/Unweighted Graph
 *        using Bidirectional Star Form (CSR + CSC) and Logical Vertex Deactivation (IndicesSet).
 *
 * This module manages graphs represented in memory using Compressed Sparse Row (CSR)
 * for outgoing edges (Forward Star) and Compressed Sparse Column (CSC) for incoming edges (Backward Star).
 * It supports double-precision weights on both vertices and edges, as well as fast logical
 * vertex activation/deactivation via the IndicesSet bitset ADT without memory reallocation.
 *
 * AED - DETI / UA
 * 2026/2027
 *
 * @author AED Team <jmadeira@ua.pt, jmr@ua.pt>
 */

#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <inttypes.h>
#include <stdbool.h>
#include "IndicesSet.h"

/**
 * @brief Opaque structure representing a Graph.
 */
typedef struct _Graph Graph;

/* ========================================================================= */
/* Creation and Destruction                                                  */
/* ========================================================================= */

/**
 * @brief Creates a new empty graph structure with a fixed number of vertices.
 *
 * @param num_vertices Number of vertices in range [0, num_vertices - 1].
 * @param is_digraph true if directed (digraph), false if undirected.
 * @param is_vertex_weighted true if vertices have associated double weights.
 * @param is_edge_weighted true if edges have associated double weights.
 * @return Pointer to the newly allocated Graph, or NULL on failure.
 */
Graph* GraphCreateEmpty(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted, bool is_edge_weighted);

/**
 * @brief Creates a complete graph (or complete digraph) where every pair of vertices is connected.
 *
 * @param num_vertices Number of vertices.
 * @param is_digraph true if directed, false if undirected.
 * @return Pointer to the newly allocated complete Graph, or NULL on failure.
 */
Graph* GraphCreateComplete(uint16_t num_vertices, bool is_digraph);

/**
 * @brief Destroys the graph pointed to by *pp and frees all associated memory.
 *
 * Sets *pp to NULL after deallocation.
 *
 * @param pp Address of the pointer to the Graph to be destroyed.
 */
void GraphDestroy(Graph** pp);

/**
 * @brief Reads and constructs a Graph from an open text file stream.
 *
 * @param f Open file pointer.
 * @return Pointer to the loaded Graph, or NULL on format/reading failure.
 */
Graph* GraphFromFile(FILE* f);

/**
 * @brief Reads and constructs a Graph from a text file path.
 *
 * @param filename Path to the file to open and read.
 * @return Pointer to the loaded Graph, or NULL on failure.
 */
Graph* GraphFromFileName(const char* filename);

/* ========================================================================= */
/* Graph Properties and Flags                                                */
/* ========================================================================= */

/**
 * @brief Gets the total number of vertices (capacity V) in the graph.
 *
 * @param g Pointer to the Graph.
 * @return Total number of vertices.
 */
uint16_t GraphGetNumVertices(const Graph* g);

/**
 * @brief Gets the total number of edges (E) in the graph.
 *
 * @param g Pointer to the Graph.
 * @return Total edge count.
 */
uint32_t GraphGetNumEdges(const Graph* g);

/**
 * @brief Checks if the graph is a directed graph (digraph).
 *
 * @param g Pointer to the Graph.
 * @return true if directed, false if undirected.
 */
bool GraphIsDigraph(const Graph* g);

/**
 * @brief Checks if vertices in the graph have associated weights.
 *
 * @param g Pointer to the Graph.
 * @return true if vertex-weighted, false otherwise.
 */
bool GraphIsVertexWeighted(const Graph* g);

/**
 * @brief Checks if edges in the graph have associated weights.
 *
 * @param g Pointer to the Graph.
 * @return true if edge-weighted, false otherwise.
 */
bool GraphIsEdgeWeighted(const Graph* g);

/* ========================================================================= */
/* Vertex Weights                                                            */
/* ========================================================================= */

/**
 * @brief Gets the weight associated with vertex v.
 *
 * @param g Pointer to the Graph.
 * @param v Vertex index (0 <= v < V).
 * @return Weight of vertex v (defaults to 1.0 if not vertex-weighted).
 */
double GraphGetVertexWeight(const Graph* g, uint16_t v);

/**
 * @brief Sets the weight associated with vertex v.
 *
 * @param g Pointer to the Graph.
 * @param v Vertex index (0 <= v < V).
 * @param weight New double-precision weight.
 * @return true if successful; false if g is NULL, not vertex-weighted, or v is out of bounds.
 */
bool GraphSetVertexWeight(Graph* g, uint16_t v, double weight);

/* ========================================================================= */
/* Edge Queries and Weights                                                  */
/* ========================================================================= */

/**
 * @brief Checks if an edge exists from vertex u to vertex v among active vertices.
 *
 * @param g Pointer to the Graph.
 * @param u Source vertex index.
 * @param v Destination vertex index.
 * @return true if edge (u -> v) exists and both u and v are active; false otherwise.
 */
bool GraphHasEdge(const Graph* g, uint16_t u, uint16_t v);

/**
 * @brief Gets the weight of the edge (u -> v).
 *
 * @param g Pointer to the Graph.
 * @param u Source vertex index.
 * @param v Destination vertex index.
 * @return Weight of edge (u -> v) if present (1.0 if unweighted); 0.0 if edge absent or inactive.
 */
double GraphGetEdgeWeight(const Graph* g, uint16_t u, uint16_t v);

/* ========================================================================= */
/* Degree Queries (Active Vertices Only)                                     */
/* ========================================================================= */

/**
 * @brief Computes the active out-degree of vertex v (number of outgoing edges to active targets).
 *
 * @param g Pointer to the Graph.
 * @param v Vertex index.
 * @return Active out-degree of vertex v in O(deg_out(v)) time.
 */
uint32_t GraphGetVertexOutDegree(const Graph* g, uint16_t v);

/**
 * @brief Computes the active in-degree of vertex v (number of incoming edges from active sources).
 *
 * @param g Pointer to the Graph.
 * @param v Vertex index.
 * @return Active in-degree of vertex v in O(deg_in(v)) time using CSC.
 */
uint32_t GraphGetVertexInDegree(const Graph* g, uint16_t v);

/**
 * @brief Computes the active total degree of vertex v.
 *
 * @param g Pointer to the Graph.
 * @param v Vertex index.
 * @return Active total degree (OutDegree for digraphs, Degree for undirected graphs).
 */
uint32_t GraphGetVertexDegree(const Graph* g, uint16_t v);

/* ========================================================================= */
/* Logical Vertex Activity and Subgraph Masking (IndicesSet Integration)     */
/* ========================================================================= */

/**
 * @brief Gets a read-only pointer to the internal set of currently active vertices.
 *
 * @param g Pointer to the Graph.
 * @return Const pointer to the active vertices IndicesSet.
 */
const IndicesSet* GraphGetActiveVertices(const Graph* g);

/**
 * @brief Checks if vertex v is currently active.
 *
 * @param g Pointer to the Graph.
 * @param v Vertex index.
 * @return true if vertex v is active; false if inactive or out of bounds.
 */
bool GraphIsVertexActive(const Graph* g, uint16_t v);

/**
 * @brief Sets the active state of a single vertex v.
 *
 * @param g Pointer to the Graph.
 * @param v Vertex index.
 * @param active true to activate, false to deactivate.
 * @return true if state changed; false if invalid or out of bounds.
 */
bool GraphSetVertexActive(Graph* g, uint16_t v, bool active);

/**
 * @brief Replaces the set of active vertices with a new IndicesSet (Logical Subgraph Masking).
 *
 * @param g Pointer to the Graph.
 * @param active_set Pointer to the IndicesSet defining active vertices.
 * @return true if successful; false if active_set is NULL or has incompatible range.
 */
bool GraphSetActiveVertices(Graph* g, const IndicesSet* active_set);

/**
 * @brief Resets all vertices to active state (reactivates entire graph).
 *
 * @param g Pointer to the Graph.
 */
void GraphResetActiveVertices(Graph* g);

/* ========================================================================= */
/* Zero-Allocation Neighbor Queries                                          */
/* ========================================================================= */

/**
 * @brief Populates a user-provided buffer with active outgoing neighbors of vertex v.
 *
 * Uses CSR (Forward Star). Does not allocate memory.
 *
 * @param g Pointer to the Graph.
 * @param v Source vertex index.
 * @param buffer Array allocated by caller with capacity >= GraphGetNumVertices(g).
 * @return Number of active outgoing neighbors written to buffer.
 */
uint32_t GraphGetActiveOutNeighbors(const Graph* g, uint16_t v, uint16_t* buffer);

/**
 * @brief Populates a user-provided buffer with active incoming neighbors of vertex v.
 *
 * Uses CSC (Backward Star). Does not allocate memory.
 *
 * @param g Pointer to the Graph.
 * @param v Destination vertex index.
 * @param buffer Array allocated by caller with capacity >= GraphGetNumVertices(g).
 * @return Number of active incoming neighbors written to buffer.
 */
uint32_t GraphGetActiveInNeighbors(const Graph* g, uint16_t v, uint16_t* buffer);

/* ========================================================================= */
/* Set Weight Computations (Combinatorial Optimization Helper)                */
/* ========================================================================= */

/**
 * @brief Computes the sum of weights of all active vertices in a given IndicesSet.
 *
 * @param g Pointer to the Graph.
 * @param vertices Pointer to the IndicesSet of vertices to sum over.
 * @return Total accumulated vertex weight.
 */
double GraphComputeSetVertexWeight(const Graph* g, const IndicesSet* vertices);

/* ========================================================================= */
/* Integrity and Invariants Verification                                     */
/* ========================================================================= */

/**
 * @brief Audits internal invariants of the Graph structure.
 *
 * Verifies non-NULL arrays, monotonically non-decreasing offset arrays (CSR & CSC),
 * boundary conditions, symmetry between CSR and CSC structures, and active vertex set validity.
 *
 * @param g Pointer to the Graph.
 * @return true if structure is strictly valid; false if corrupted.
 */
bool GraphCheckInvariants(const Graph* g);

/* ========================================================================= */
/* Display & Export Operations                                               */
/* ========================================================================= */

/**
 * @brief Displays graph structural information and adjacency data to stdout.
 *
 * @param g Pointer to the Graph.
 */
void GraphDisplay(const Graph* g);

/**
 * @brief Outputs graph specification in Graphviz DOT format to stdout.
 *
 * @param g Pointer to the Graph.
 */
void GraphDisplayDOT(const Graph* g);

/**
 * @brief Writes graph specification in Graphviz DOT format to an open file stream.
 *
 * @param g Pointer to the Graph.
 * @param f Open file pointer.
 */
void GraphToDOTFile(const Graph* g, FILE* f);

#endif // GRAPH_H
