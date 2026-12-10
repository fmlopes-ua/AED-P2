/**
 * @file GraphGenerator.c
 * @brief Reference Implementation of the Graph Generator ADT for Synthetic Benchmarks.
 *
 * AED - DETI / UA
 * 2026/2027
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
#include "GraphGenerator.h"

static double rand_double(double min_val, double max_val) {
    if (min_val >= max_val) return min_val;
    double scale = (double)rand() / (double)RAND_MAX;
    return min_val + scale * (max_val - min_val);
}

static FILE* open_temp_stream(char* fallback_filename) {
    FILE* tmp = tmpfile();
    if (!tmp) {
        snprintf(fallback_filename, 256, ".graph_gen_tmp_%u.txt", (unsigned int)rand());
        tmp = fopen(fallback_filename, "w+");
    } else {
        fallback_filename[0] = '\0';
    }
    return tmp;
}

static void close_temp_stream(FILE* tmp, const char* fallback_filename) {
    if (tmp) fclose(tmp);
    if (fallback_filename && fallback_filename[0] != '\0') {
        remove(fallback_filename);
    }
}

GraphGenParams GraphGenDefaultParams(uint16_t num_vertices) {
    GraphGenParams p;
    p.num_vertices = (num_vertices == 0) ? 10 : num_vertices;
    p.edge_probability = 0.20;
    p.target_num_edges = (uint32_t)p.num_vertices * 2;
    p.is_digraph = false;
    p.is_vertex_weighted = true;
    p.is_edge_weighted = false;
    p.min_vertex_weight = 1.0;
    p.max_vertex_weight = 50.0;
    p.min_edge_weight = 1.0;
    p.max_edge_weight = 10.0;
    p.seed = 42;
    return p;
}

Graph* GraphGenRandomER(const GraphGenParams* params) {
    if (!params || params->num_vertices == 0) return NULL;

    srand(params->seed == 0 ? (unsigned int)time(NULL) : params->seed);

    char fallback_fname[256];
    FILE* tmp = open_temp_stream(fallback_fname);
    if (!tmp) return NULL;

    fprintf(tmp, "%" PRIu16 " %d %d %d\n",
            params->num_vertices,
            params->is_digraph ? 1 : 0,
            params->is_vertex_weighted ? 1 : 0,
            params->is_edge_weighted ? 1 : 0);

    if (params->is_vertex_weighted) {
        for (uint16_t v = 0; v < params->num_vertices; v++) {
            double w = rand_double(params->min_vertex_weight, params->max_vertex_weight);
            fprintf(tmp, "V %" PRIu16 " %.4f\n", v, w);
        }
    }

    uint16_t V = params->num_vertices;
    double p = params->edge_probability;

    for (uint16_t u = 0; u < V; u++) {
        uint16_t start_v = params->is_digraph ? 0 : (u + 1);
        for (uint16_t v = start_v; v < V; v++) {
            if (u == v) continue;

            double r = (double)rand() / (double)RAND_MAX;
            if (r <= p) {
                if (params->is_edge_weighted) {
                    double ew = rand_double(params->min_edge_weight, params->max_edge_weight);
                    fprintf(tmp, "%" PRIu16 " %" PRIu16 " %.4f\n", u, v, ew);
                } else {
                    fprintf(tmp, "%" PRIu16 " %" PRIu16 "\n", u, v);
                }
            }
        }
    }

    fseek(tmp, 0, SEEK_SET);
    Graph* g = GraphFromFile(tmp);
    close_temp_stream(tmp, fallback_fname);

    return g;
}

Graph* GraphGenRandomEdges(const GraphGenParams* params) {
    if (!params || params->num_vertices == 0) return NULL;

    srand(params->seed == 0 ? (unsigned int)time(NULL) : params->seed);

    char fallback_fname[256];
    FILE* tmp = open_temp_stream(fallback_fname);
    if (!tmp) return NULL;

    fprintf(tmp, "%" PRIu16 " %d %d %d\n",
            params->num_vertices,
            params->is_digraph ? 1 : 0,
            params->is_vertex_weighted ? 1 : 0,
            params->is_edge_weighted ? 1 : 0);

    if (params->is_vertex_weighted) {
        for (uint16_t v = 0; v < params->num_vertices; v++) {
            double w = rand_double(params->min_vertex_weight, params->max_vertex_weight);
            fprintf(tmp, "V %" PRIu16 " %.4f\n", v, w);
        }
    }

    uint16_t V = params->num_vertices;
    uint32_t max_possible = params->is_digraph ? ((uint32_t)V * (V - 1)) : ((uint32_t)V * (V - 1) / 2);
    uint32_t target_e = params->target_num_edges;
    if (target_e > max_possible) target_e = max_possible;

    uint32_t added = 0;
    while (added < target_e) {
        uint16_t u = (uint16_t)(rand() % V);
        uint16_t v = (uint16_t)(rand() % V);
        if (u == v) continue;
        if (!params->is_digraph && u > v) {
            uint16_t swap = u; u = v; v = swap;
        }

        if (params->is_edge_weighted) {
            double ew = rand_double(params->min_edge_weight, params->max_edge_weight);
            fprintf(tmp, "%" PRIu16 " %" PRIu16 " %.4f\n", u, v, ew);
        } else {
            fprintf(tmp, "%" PRIu16 " %" PRIu16 "\n", u, v);
        }
        added++;
    }

    fseek(tmp, 0, SEEK_SET);
    Graph* g = GraphFromFile(tmp);
    close_temp_stream(tmp, fallback_fname);

    return g;
}

Graph* GraphGenStar(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted) {
    if (num_vertices == 0) return NULL;

    char fallback_fname[256];
    FILE* tmp = open_temp_stream(fallback_fname);
    if (!tmp) return NULL;

    fprintf(tmp, "%" PRIu16 " %d %d 0\n", num_vertices, is_digraph ? 1 : 0, is_vertex_weighted ? 1 : 0);

    if (is_vertex_weighted) {
        for (uint16_t v = 0; v < num_vertices; v++) {
            fprintf(tmp, "V %" PRIu16 " %.4f\n", v, (v == 0) ? 10.0 : 1.0);
        }
    }

    for (uint16_t v = 1; v < num_vertices; v++) {
        fprintf(tmp, "0 %" PRIu16 "\n", v);
    }

    fseek(tmp, 0, SEEK_SET);
    Graph* g = GraphFromFile(tmp);
    close_temp_stream(tmp, fallback_fname);

    return g;
}

Graph* GraphGenCycle(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted) {
    if (num_vertices == 0) return NULL;

    char fallback_fname[256];
    FILE* tmp = open_temp_stream(fallback_fname);
    if (!tmp) return NULL;

    fprintf(tmp, "%" PRIu16 " %d %d 0\n", num_vertices, is_digraph ? 1 : 0, is_vertex_weighted ? 1 : 0);

    if (is_vertex_weighted) {
        for (uint16_t v = 0; v < num_vertices; v++) {
            fprintf(tmp, "V %" PRIu16 " 1.0\n", v);
        }
    }

    for (uint16_t i = 0; i < num_vertices; i++) {
        uint16_t next = (uint16_t)((i + 1) % num_vertices);
        if (is_digraph || i < next) {
            fprintf(tmp, "%" PRIu16 " %" PRIu16 "\n", i, next);
        }
    }

    fseek(tmp, 0, SEEK_SET);
    Graph* g = GraphFromFile(tmp);
    close_temp_stream(tmp, fallback_fname);

    return g;
}

Graph* GraphGenPath(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted) {
    if (num_vertices == 0) return NULL;

    char fallback_fname[256];
    FILE* tmp = open_temp_stream(fallback_fname);
    if (!tmp) return NULL;

    fprintf(tmp, "%" PRIu16 " %d %d 0\n", num_vertices, is_digraph ? 1 : 0, is_vertex_weighted ? 1 : 0);

    if (is_vertex_weighted) {
        for (uint16_t v = 0; v < num_vertices; v++) {
            fprintf(tmp, "V %" PRIu16 " 1.0\n", v);
        }
    }

    for (uint16_t i = 0; i < num_vertices - 1; i++) {
        fprintf(tmp, "%" PRIu16 " %" PRIu16 "\n", i, (uint16_t)(i + 1));
    }

    fseek(tmp, 0, SEEK_SET);
    Graph* g = GraphFromFile(tmp);
    close_temp_stream(tmp, fallback_fname);

    return g;
}

Graph* GraphGenCompleteTopology(uint16_t num_vertices, bool is_digraph, bool is_vertex_weighted) {
    Graph* g = GraphCreateComplete(num_vertices, is_digraph);
    if (!g) return NULL;

    if (is_vertex_weighted) {
        for (uint16_t v = 0; v < num_vertices; v++) {
            GraphSetVertexWeight(g, v, 1.0);
        }
    }
    return g;
}

Graph* GraphGenGrid(uint16_t rows, uint16_t cols, bool is_digraph, bool is_vertex_weighted) {
    if (rows == 0 || cols == 0) return NULL;

    uint32_t total_v = (uint32_t)rows * cols;
    if (total_v > 65535) return NULL;

    uint16_t num_v = (uint16_t)total_v;

    char fallback_fname[256];
    FILE* tmp = open_temp_stream(fallback_fname);
    if (!tmp) return NULL;

    fprintf(tmp, "%" PRIu16 " %d %d 0\n", num_v, is_digraph ? 1 : 0, is_vertex_weighted ? 1 : 0);

    if (is_vertex_weighted) {
        for (uint16_t v = 0; v < num_v; v++) {
            fprintf(tmp, "V %" PRIu16 " 1.0\n", v);
        }
    }

    for (uint16_t r = 0; r < rows; r++) {
        for (uint16_t c = 0; c < cols; c++) {
            uint16_t u = r * cols + c;

            if (c + 1 < cols) {
                uint16_t v_right = r * cols + (c + 1);
                fprintf(tmp, "%" PRIu16 " %" PRIu16 "\n", u, v_right);
            }
            if (r + 1 < rows) {
                uint16_t v_down = (r + 1) * cols + c;
                fprintf(tmp, "%" PRIu16 " %" PRIu16 "\n", u, v_down);
            }
        }
    }

    fseek(tmp, 0, SEEK_SET);
    Graph* g = GraphFromFile(tmp);
    close_temp_stream(tmp, fallback_fname);

    return g;
}

bool GraphSaveToFileStream(const Graph* g, FILE* f) {
    if (!g || !f) return false;

    uint16_t V = GraphGetNumVertices(g);
    bool is_dig = GraphIsDigraph(g);
    bool is_vw = GraphIsVertexWeighted(g);
    bool is_ew = GraphIsEdgeWeighted(g);

    fprintf(f, "%" PRIu16 " %d %d %d\n", V, is_dig ? 1 : 0, is_vw ? 1 : 0, is_ew ? 1 : 0);

    if (is_vw) {
        for (uint16_t v = 0; v < V; v++) {
            fprintf(f, "V %" PRIu16 " %.4f\n", v, GraphGetVertexWeight(g, v));
        }
    }

    uint16_t* neighbors = (uint16_t*)malloc(V * sizeof(uint16_t));
    if (!neighbors) return false;

    for (uint16_t u = 0; u < V; u++) {
        uint32_t deg = GraphGetActiveOutNeighbors(g, u, neighbors);
        for (uint32_t i = 0; i < deg; i++) {
            uint16_t v = neighbors[i];
            if (!is_dig && u > v) continue;

            if (is_ew) {
                fprintf(f, "%" PRIu16 " %" PRIu16 " %.4f\n", u, v, GraphGetEdgeWeight(g, u, v));
            } else {
                fprintf(f, "%" PRIu16 " %" PRIu16 "\n", u, v);
            }
        }
    }

    free(neighbors);
    return true;
}

bool GraphSaveToFile(const Graph* g, const char* filename) {
    if (!g || !filename) return false;
    FILE* f = fopen(filename, "w");
    if (!f) return false;
    bool success = GraphSaveToFileStream(g, f);
    fclose(f);
    return success;
}
